#include "components/Dropdown.hpp"

#include <algorithm>

namespace ZenitUI::UI
{
    namespace
    {
        bool focusBelongsToSubtree(const Layout &root, const Layout *focused)
        {
            return focused && (focused == &root || root.isAncestorOf(focused));
        }

        bool consumeEscapeKey(UIContext &ctx)
        {
            auto &keys = ctx.inputEvents.keys;
            auto it = std::find(keys.begin(), keys.end(), Key::Escape);
            if (it == keys.end())
                return false;
            keys.erase(it);
            return true;
        }
    } // namespace

    Dropdown::Dropdown(std::vector<std::string> options, int selected)
        : TLayout<Dropdown>(LayoutType::Vertical),
          options(std::move(options)),
          selected(selected)
    {
    }

    const std::string &Dropdown::getSelectedText() const
    {
        static const std::string empty;
        if (selected < 0 || selected >= (int)options.size())
            return empty;
        return options[selected];
    }

    void Dropdown::setOptions(std::vector<std::string> newOptions, int newSelected, bool fireChange)
    {
        options = std::move(newOptions);
        if (options.empty())
            selected = -1;
        else
            selected = std::clamp(newSelected, 0, (int)options.size() - 1);

        if (listContainer)
            rebuildList();

        refreshButtonText();
        updateListStyles();
        internal_.pendingTransition = 1;

        if (fireChange && onChange && selected >= 0 && selected < (int)options.size())
            onChange(selected, options[selected]);
    }

    void Dropdown::setSelected(int idx, bool fireChange)
    {
        if (idx < 0 || idx >= (int)options.size())
            return;
        selected = idx;
        refreshButtonText();
        updateListStyles();
        if (fireChange && onChange)
            onChange(selected, options[selected]);
        internal_.pendingTransition = 1;
    }

    bool Dropdown::setSelectedByText(const std::string &value, bool fireChange)
    {
        for (size_t i = 0; i < options.size(); ++i)
        {
            if (options[i] == value)
            {
                setSelected((int)i, fireChange);
                return true;
            }
        }
        return false;
    }

    void Dropdown::setOpen(bool o)
    {
        if (isOpen == o)
            return;
        if (o)
        {
            if (auto *ctx = context())
            {
                auto cur = ctx->focusedNode.lock();
                if (cur && !focusBelongsToSubtree(*this, cur.get()))
                    prevFocus_ = cur;
                else
                    prevFocus_.reset();
            }
            isOpen = true;
            applyOpenState();
            if (onOpenChanged)
                onOpenChanged(true);
            return;
        }
        closeInternal(true);
    }

    void Dropdown::closeInternal(bool restoreFocus)
    {
        if (!isOpen)
            return;
        isOpen = false;

        if (auto *ctx = context())
        {
            auto cur = ctx->focusedNode.lock();
            const bool inList = listContainer && focusBelongsToSubtree(*listContainer, cur.get());
            if (inList)
                ctx->releaseFocus();

            if (restoreFocus && (inList || !cur))
            {
                if (auto prev = prevFocus_.lock())
                {
                    if (prev.get() != this &&
                        !isAncestorOf(prev.get()) &&
                        prev->context() == ctx &&
                        prev->isFocusable())
                    {
                        ctx->requestFocus(prev);
                    }
                }
                else if (inList && isFocusable())
                {
                    ctx->requestFocus(shared_from_this());
                }
            }
        }
        prevFocus_.reset();

        applyOpenState();
        if (onOpenChanged)
            onOpenChanged(false);
    }

    void Dropdown::onEnabledChanged(bool nowEnabled)
    {
        if (!nowEnabled && isOpen)
        {
            isOpen = false;
            applyOpenState();
            if (onOpenChanged)
                onOpenChanged(false);
        }
    }

    void Dropdown::onUpdate(float /*dt*/)
    {
        auto *ctx = context();
        if (!ctx)
            return;

        if (isOpen && consumeEscapeKey(*ctx))
        {
            closeInternal(true);
            return;
        }

        if (ctx->hasFocus(this))
        {
            for (int k : ctx->inputEvents.keys)
            {
                if (k == Key::Down)
                {
                    if (!isOpen)
                    {
                        setOpen(true);
                    }
                    else if (!options.empty())
                    {
                        int next = std::min(selected + 1, (int)options.size() - 1);
                        if (next >= 0 && next != selected)
                        {
                            setSelected(next);
                            if (listContainer && next < (int)listContainer->children.size())
                                listContainer->children[next]->scrollIntoView();
                        }
                    }
                }
                else if (k == Key::Up)
                {
                    if (isOpen && !options.empty())
                    {
                        int prev = std::max(selected - 1, 0);
                        if (prev < (int)options.size() && prev != selected)
                        {
                            setSelected(prev);
                            if (listContainer && prev < (int)listContainer->children.size())
                                listContainer->children[prev]->scrollIntoView();
                        }
                    }
                }
                else if (k == Key::Enter || k == Key::Space)
                {
                    setOpen(!isOpen);
                    if (isOpen && listContainer &&
                        selected >= 0 && selected < (int)listContainer->children.size())
                        listContainer->children[selected]->scrollIntoView();
                }
            }
        }

        if (!isOpen)
            return;

        if (button)
        {
            Rect br = button->getRect();
            Layout *p = getParent().get();
            while (p)
            {
                const auto &st = p->getStyle();
                if (st.overflowX != Overflow::Visible || st.overflowY != Overflow::Visible)
                {
                    Rect pr = p->getRect();
                    if (br.y + br.height <= pr.y || br.y >= pr.y + pr.height ||
                        br.x + br.width <= pr.x || br.x >= pr.x + pr.width)
                    {
                        closeInternal(false);
                        return;
                    }
                }
                p = p->getParent().get();
            }
        }

        if (ctx->pointer[MouseButton::Left].pressed || ctx->pointer[MouseButton::Right].pressed)
        {
            if (!rect.contains(ctx->pointer.pos) &&
                !listContainer->getRect().contains(ctx->pointer.pos))
            {
                closeInternal(false);
            }
        }
    }

    void Dropdown::onBuild()
    {
        setStyleTag("Dropdown");
        setInteractive(true);
        setFocusable(true);
        internal_.pendingTransition = 1;
        getInlineBase().position = Position::Relative;
        getInlineBase().zIndex = ZIndex(10);

        button = Btn("", [this]()
                     {
            auto *ctx = context();
            if (!ctx)
                return;
            ctx->requestFocus(shared_from_this());
            toggleOpen(); });
        button->cls("dropdown-trigger");
        button->setFocusable(false);

        button->getInlineBase().alignH = Align::Stretch;
        auto &btnDef = button->getInlineDefaults();
        btnDef.minWidth = Px(120.0f);
        btnDef.height = VH(3.0f);
        btnDef.background = Color{40, 40, 45, 255};
        btnDef.radius = Px(6.0f);
        btnDef.borderColor = Color{70, 70, 80, 255};
        btnDef.borderWidth = Px(1.0f);
        btnDef.alignItems = Align::Center;
        btnDef.overflowX = Overflow::Hidden;

        for (const auto &c : button->children)
        {
            if (auto lbl = std::dynamic_pointer_cast<Text>(c))
            {
                auto &lblDef = lbl->getInlineDefaults();
                lblDef.maxWidth = Percent(100.0f);
                lblDef.whiteSpace = WhiteSpace::Nowrap;
                lblDef.textOverflow = TextOverflow::Ellipsis;
                break;
            }
        }
        addChild(button);

        listContainer = std::make_shared<ScrollView>();
        listContainer->cls("dropdown-list");
        listContainer->getInlineBase().position = Position::Absolute;
        listContainer->setPortal(true);

        auto &listDef = listContainer->getInlineDefaults();
        listDef.width = VW(15.0f);
        listDef.background = Color{26, 26, 30, 255};
        listDef.borderColor = Color{60, 60, 70, 255};
        listDef.borderWidth = Px(1.0f);
        listDef.radius = Px(6.0f);
        listDef.alignItems = Align::Stretch;
        listDef.overflowX = Overflow::Hidden;
        listDef.overflowY = Overflow::Auto;

        rebuildList();
        addChild(listContainer);
        isOpen = false;
        applyOpenState();
        refreshButtonText();
        updateListStyles();
    }

    void Dropdown::arrange(Rect space)
    {
        TLayout<Dropdown>::arrange(space);
        if (!button || !listContainer)
            return;

        float scrollX = 0.0f;
        float scrollY = 0.0f;
        Layout *p = getParent().get();
        while (p)
        {
            const auto &st = p->getStyle();
            if (st.overflowX != Overflow::Visible ||
                st.overflowY != Overflow::Visible)
            {
                scrollX += p->getScrollX();
                scrollY += p->getScrollY();
            }
            p = p->getParent().get();
        }

        positionList(scrollX, scrollY);
    }

    void Dropdown::translateSubtree(float dx, float dy)
    {
        TLayout<Dropdown>::translateSubtree(dx, dy);
        positionList(0.0f, 0.0f);
    }

    void Dropdown::toggleOpen()
    {
        setOpen(!isOpen);
    }

    void Dropdown::applyOpenState()
    {
        if (!listContainer)
            return;
        listContainer->setEnabled(isOpen);
        listContainer->setInteractive(isOpen);
        listContainer->getInlineBase().opacity = isOpen ? 1.0f : 0.0f;
        internal_.pendingTransition = 1;
    }

    void Dropdown::rebuildList()
    {
        if (!listContainer)
            return;
        listContainer->removeAllChildren();

        int visibleRows = std::clamp((int)options.size(), 1, 6);
        listContainer->getInlineDefaults().height = Px(8.0f + visibleRows * 34.0f);

        for (size_t i = 0; i < options.size(); ++i)
        {
            int idx = (int)i;
            auto item = Label(options[i]);
            item->cls("dropdown-item");
            auto &itemDef = item->getInlineDefaults();
            itemDef.width = Percent(100.0f);
            itemDef.minWidth = Px(0.0f);
            itemDef.padding = Spacing(Px(8.0f), Px(12.0f));
            itemDef.verticalAlign = Align::Center;
            itemDef.whiteSpace = WhiteSpace::Nowrap;
            itemDef.textOverflow = TextOverflow::Ellipsis;
            item->setInteractive(true);
            item->setFocusable(false);

            item->onClick = [this, idx]()
            {
                auto *ctx = context();
                if (!ctx)
                    return;
                ctx->requestFocus(shared_from_this());
                setSelected(idx);
                setOpen(false);
            };
            listContainer->addChild(item);
        }
    }

    void Dropdown::positionList(float scrollX, float scrollY)
    {
        if (!button || !listContainer)
            return;

        Rect btnRect = button->getRect();
        const float btnScreenX = btnRect.x - scrollX;
        const float btnScreenY = btnRect.y - scrollY;

        const Vec2 vp = viewportSize();
        const Rect clip = {0.0f, 0.0f, vp.x, vp.y};

        float listH = listContainer->getMeasuredSize().y;
        float desiredY = btnScreenY + btnRect.height + 4.0f;

        const float spaceBelow = (clip.y + clip.height) - desiredY;
        const float spaceAbove = btnScreenY - clip.y;

        if (listH <= spaceBelow)
        {
        }
        else if (listH <= spaceAbove)
        {
            desiredY = btnScreenY - listH - 4.0f;
        }
        else
        {
            if (spaceBelow >= spaceAbove)
            {
                listH = std::max(20.0f, spaceBelow);
            }
            else
            {
                listH = std::max(20.0f, spaceAbove);
                desiredY = btnScreenY - listH - 4.0f;
            }
        }

        listContainer->arrange({btnScreenX, desiredY, btnRect.width, listH});
    }

    void Dropdown::refreshButtonText()
    {
        if (!button)
            return;
        if (selected < 0 || selected >= (int)options.size())
            button->setText("");
        else
            button->setText(options[selected]);
    }

    void Dropdown::updateListStyles()
    {
        if (!listContainer)
            return;
        for (size_t i = 0; i < listContainer->children.size(); ++i)
        {
            auto &item = listContainer->children[i];
            item->setChecked((int)i == selected);
        }
    }
} // namespace ZenitUI::UI