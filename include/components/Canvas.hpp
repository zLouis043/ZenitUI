#pragma once

/**
 * \file Canvas.hpp
 * \brief An off-screen rendering surface with optional post-effect.
 *
 * `CanvasLayout` renders its entire subtree into an off-screen target, then
 * blits the target into its own rect with an optional shader effect applied.
 * The target is created lazily on first draw, re-created when the canvas size
 * changes, and released on detach or destruction.
 */

#include "Common.hpp"
#include "Layout.hpp"

namespace ZenitUI::UI
{
    /** \addtogroup grp_widgets
     *  @{
     */

    /**
     * \class CanvasLayout
     * \brief A subtree rendered into an off-screen target.
     *
     * Style tag: `"Canvas"`. Interactive.
     */
    class CanvasLayout : public TLayout<CanvasLayout>
    {
    public:
        CanvasLayout();
        ~CanvasLayout() override;

        /** \brief Render the subtree into the off-screen target, then blit with effect. */
        void draw(float parentOp = 1.0f) override;

    protected:
        void onDetachContext(UIContext *oldCtx) override;

    private:
        TargetHandle target;
    };
    /** @} */
} // namespace ZenitUI::UI