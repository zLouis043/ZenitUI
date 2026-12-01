/**
 * \file main.cpp
 * \brief Example 05 — Reactive data binding with `Bindable<T>`, `bindTo`, and RAII `Subscription`.
 *
 * \par What this example demonstrates
 * Decoupling application state from UI widgets using ZenitUI's header-only
 * `Bindable<T>` observable model, lifetime-safe `bindTo()` bindings, derived
 * readouts, and RAII `Subscription` disconnection at runtime.
 *
 * \par How it works
 * 1. `AudioModel` owns `Bindable<float>` channels (`master`, `music`, `sfx`),
 *    a `Bindable<bool>` mute flag, and derived `Bindable<std::string>` labels.
 *    The model is stored in a `std::shared_ptr` and attached to the root node
 *    via `ui.root()->retainObject(model)` so its lifetime matches the UI tree
 *    with zero reference cycles.
 * 2. `ProgressBar` and `Text` widgets subscribe directly via `bindTo(widget,
 *    &Widget::setter, true)` — `bindTo` holds a `std::weak_ptr` internally and
 *    pushes the initial value immediately.
 * 3. `Slider` and `Toggle` widgets synchronize two-way: user input writes into
 *    `Bindable::set()`, while `onChanged()` pushes programmatic model updates
 *    (such as preset buttons) back using `setValue(v, false)` / `setChecked(b)`
 *    without triggering feedback loops.
 * 4. The "Live Meter Binding" button resets or re-creates an optional RAII
 *    `Subscription` (`std::optional<Subscription>`), demonstrating immediate
 *    unsubscription when a token is destroyed.
 *
 * \par Expected behavior
 * Dragging any slider or toggling Mute updates the progress bars, effective
 * output percentages, and status readout simultaneously. Clicking presets
 * (`Balanced`, `Cinematic`, `Night Mode`, `Mute All`) writes only to the model
 * and every bound control follows automatically. Disconnecting the Live Meter
 * freezes the Master progress bar until reconnected, while the slider and text
 * readout remain live.
 *
 * \par ZenitUI features used
 * - `Bindable<T>` (`set`, `get`, `onChanged`, `bindTo`) and move-only RAII `Subscription`
 * - `Layout::retainObject()` for cycle-free model ownership
 * - `Slider::setValue(v, false)`, `ProgressBar::setValue()`, `Toggle::setChecked()`
 * - Responsive `ScrollView`, wrapping rows, and `@ref` helpers
 */

#include "ExampleHost.hpp"

#include <cmath>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace ZenitUI;

static constexpr const char *kStyle = R"zs(
    :root {
        font: inter;
        font-size: 14px;
        letter-spacing: 0px;
        color: #E5E7EB;
    }

    .page {
        width: 100%;
        height: 100%;
        background: #0D1017;
        padding: 24px;
        overflow-x: hidden;
        overflow-y: auto;
    }

    .shell {
        width: 100%;
        max-width: 720px;
        margin: auto;
        gap: 16px;
    }

    .title {
        font: inter-bold;
        font-size: 24px;
        color: #F8FAFC;
    }

    .muted {
        font-size: 13px;
        color: #94A3B8;
    }

    .card {
        width: 100%;
        background: #151924;
        border-width: 1px;
        border-color: #262E42;
        radius: 12px;
        padding: 20px;
        gap: 14px;
    }

    .section-title {
        font: inter-semibold;
        font-size: 15px;
        color: #F1F5F9;
    }

    .channel {
        width: 100%;
        gap: 8px;
    }

    .pct {
        font: inter-semibold;
        font-size: 13px;
        color: #38BDF8;
    }

    .btn-row {
        width: 100%;
        gap: 10px;
        wrap: true;
        align-items: center;
    }

    Button.preset {
        padding: 8px 14px;
        radius: 8px;
        background: #1F2638;
        border-width: 1px;
        border-color: #334155;
        color: #E2E8F0;
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.preset:hover {
        background: #2A344D;
        border-color: #38BDF8;
    }

    Button.accent {
        padding: 8px 14px;
        radius: 8px;
        background: #2563EB;
        border-width: 1px;
        border-color: #3B82F6;
        color: #FFFFFF;
        cursor: pointer;
        transition-time: 0.12;
    }
    Button.accent:hover {
        background: #3B82F6;
    }

    .summary {
        width: 100%;
        padding: 12px 14px;
        radius: 8px;
        background: #10141F;
        border-left: 3px;
        border-color: #38BDF8;
        color: #CBD5E1;
        font-size: 13px;
    }
)zs";

static constexpr const char *kMarkup = R"zm(
    ScrollView.page {
        VStack.shell {
            VStack width="100%" gap="4px" {
                Text.title wrap="true" "Audio Mixer — Reactive Data Binding"
                Text.muted wrap="true" "One Bindable<T> model drives multiple widgets via bindTo() and RAII Subscriptions."
            }

            VStack.card {
                HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="10px" {
                    Text.section-title "Presets (Model-Only Writes)"
                    HStack gap="10px" align-items="center" {
                        Text.muted "Mute Output"
                        Toggle@muteToggle checked="false"
                    }
                }
                HStack.btn-row {
                    Button.preset@presetBalanced "Balanced"
                    Button.preset@presetCinema "Cinematic"
                    Button.preset@presetNight "Night Mode"
                    Button.preset@presetMute "Mute All"
                }
            }

            VStack.card {
                HStack width="100%" justify="space-between" align-items="center" wrap="true" gap="8px" {
                    Text.section-title "Mixer Channels"
                    Button.accent@toggleSub "Disconnect Master Meter"
                }

                VStack.channel {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text "Master Output"
                        Text.pct@masterPct "80%"
                    }
                    Slider@masterSlider width="100%" value="0.8"
                    ProgressBar@masterBar width="100%" height="8px" value="0.8"
                }

                VStack.channel {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text "Music Bus"
                        Text.pct@musicPct "65%"
                    }
                    Slider@musicSlider width="100%" value="0.65"
                    ProgressBar@musicBar width="100%" height="8px" value="0.65"
                }

                VStack.channel {
                    HStack width="100%" justify="space-between" align-items="center" {
                        Text "Sound Effects Bus"
                        Text.pct@sfxPct "90%"
                    }
                    Slider@sfxSlider width="100%" value="0.9"
                    ProgressBar@sfxBar width="100%" height="8px" value="0.9"
                }
            }

            Text.summary@summary wrap="true" ""
        }
    }
)zm";

namespace
{
    struct AudioModel
    {
        Bindable<float> master{0.80f};
        Bindable<float> music{0.65f};
        Bindable<float> sfx{0.90f};
        Bindable<bool> muted{false};
        Bindable<std::string> summary{""};

        std::vector<std::shared_ptr<void>> subs;
        std::optional<Bindable<float>::Subscription> masterMeterSub;

        template <typename Sub>
        void keepSub(Sub &&sub)
        {
            subs.push_back(std::make_shared<std::decay_t<Sub>>(std::forward<Sub>(sub)));
        }
    };

    std::string fmtPct(float v)
    {
        return std::to_string(static_cast<int>(std::lround(v * 100.0f))) + "%";
    }
} // namespace

int main()
{
    WindowConfig cfg;
    cfg.title = "ZenitUI 05 — Data Binding (Bindable<T>)";
    cfg.width = 860;
    cfg.height = 680;
    cfg.minWidth = 440;
    cfg.minHeight = 460;

    return ZenitExample::runApp(cfg, [](UIContext &ctx, IBackend &) -> std::shared_ptr<Layout> {
        ZenitExample::loadDefaultFonts(ctx);
        ZMarkup::loadStyleString(kStyle, ctx.theme);

        auto ui = ZMarkup::build(kMarkup, ctx);
        auto model = std::make_shared<AudioModel>();

        // Keep model & subscriptions alive for as long as the UI root lives.
        ui.root()->retainObject(model);

        auto masterSlider = ui.ref<UI::Slider>("masterSlider");
        auto musicSlider = ui.ref<UI::Slider>("musicSlider");
        auto sfxSlider = ui.ref<UI::Slider>("sfxSlider");
        auto masterBar = ui.ref<UI::ProgressBar>("masterBar");
        auto musicBar = ui.ref<UI::ProgressBar>("musicBar");
        auto sfxBar = ui.ref<UI::ProgressBar>("sfxBar");
        auto masterPct = ui.ref<UI::Text>("masterPct");
        auto musicPct = ui.ref<UI::Text>("musicPct");
        auto sfxPct = ui.ref<UI::Text>("sfxPct");
        auto muteToggle = ui.ref<UI::Toggle>("muteToggle");
        auto summaryLbl = ui.ref<UI::Text>("summary");
        auto toggleSubBtn = ui.ref<UI::Button>("toggleSub");

        auto recomputeSummary = [m = model.get()]() {
            const float effMaster = m->muted.get() ? 0.0f : m->master.get();
            const float effMusic = effMaster * m->music.get();
            const float effSfx = effMaster * m->sfx.get();
            std::string s = m->muted.get() ? "[MUTED] " : "[LIVE] ";
            s += "Effective output — Master: " + fmtPct(effMaster) +
                 " | Music: " + fmtPct(effMusic) +
                 " | SFX: " + fmtPct(effSfx) +
                 " | Master meter binding: " + (m->masterMeterSub.has_value() ? "connected" : "disconnected (RAII reset)");
            m->summary.set(std::move(s));
        };

        // 1. Direct lifetime-safe bindTo() bindings.
        model->masterMeterSub.emplace(model->master.bindTo(masterBar, &UI::ProgressBar::setValue, true));
        model->keepSub(model->music.bindTo(musicBar, &UI::ProgressBar::setValue, true));
        model->keepSub(model->sfx.bindTo(sfxBar, &UI::ProgressBar::setValue, true));
        model->keepSub(model->summary.bindTo(summaryLbl, &UI::Text::setText, true));

        // 2. Model -> Slider / Label / Summary bindings.
        auto bindChannel = [&](Bindable<float> &prop,
                               std::weak_ptr<UI::Slider> sliderW,
                               std::weak_ptr<UI::Text> pctW) {
            model->keepSub(prop.onChanged([sliderW, pctW, recomputeSummary](float v) {
                if (auto s = sliderW.lock())
                    s->setValue(v, false);
                if (auto p = pctW.lock())
                    p->setText(fmtPct(v));
                recomputeSummary();
            }, true));
        };

        bindChannel(model->master, masterSlider, masterPct);
        bindChannel(model->music, musicSlider, musicPct);
        bindChannel(model->sfx, sfxSlider, sfxPct);

        std::weak_ptr<UI::Toggle> muteW = muteToggle;
        model->keepSub(model->muted.onChanged([muteW, recomputeSummary](bool isMuted) {
            if (auto t = muteW.lock())
                t->setChecked(isMuted);
            recomputeSummary();
        }, true));

        // 3. Widget -> Model writes.
        ui.onValueChangedRef("masterSlider", [m = model.get()](float v) { m->master.set(v); });
        ui.onValueChangedRef("musicSlider", [m = model.get()](float v) { m->music.set(v); });
        ui.onValueChangedRef("sfxSlider", [m = model.get()](float v) { m->sfx.set(v); });
        ui.onToggleRef("muteToggle", [m = model.get()](bool on) { m->muted.set(on); });

        // 4. Presets mutate only the Bindable model.
        ui.onClickRef("presetBalanced", [m = model.get()]() {
            m->muted.set(false);
            m->master.set(0.80f);
            m->music.set(0.65f);
            m->sfx.set(0.90f);
        });
        ui.onClickRef("presetCinema", [m = model.get()]() {
            m->muted.set(false);
            m->master.set(1.00f);
            m->music.set(0.95f);
            m->sfx.set(0.85f);
        });
        ui.onClickRef("presetNight", [m = model.get()]() {
            m->muted.set(false);
            m->master.set(0.45f);
            m->music.set(0.40f);
            m->sfx.set(0.35f);
        });
        ui.onClickRef("presetMute", [m = model.get()]() {
            m->muted.set(true);
        });

        // 5. Demonstrate RAII Subscription disconnect / reconnect at runtime.
        std::weak_ptr<UI::ProgressBar> masterBarW = masterBar;
        std::weak_ptr<UI::Button> toggleBtnW = toggleSubBtn;
        ui.onClickRef("toggleSub", [m = model.get(), masterBarW, toggleBtnW, recomputeSummary]() {
            if (m->masterMeterSub.has_value())
            {
                m->masterMeterSub.reset();
                if (auto b = toggleBtnW.lock())
                    b->setText("Reconnect Master Meter");
            }
            else if (auto bar = masterBarW.lock())
            {
                m->masterMeterSub.emplace(m->master.bindTo(bar, &UI::ProgressBar::setValue, true));
                if (auto b = toggleBtnW.lock())
                    b->setText("Disconnect Master Meter");
            }
            recomputeSummary();
        });

        return ui.root();
    });
}