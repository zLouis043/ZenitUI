#pragma once

/**
 * \file UIEnums.hpp
 * \brief Small enumerations describing layout strategy and interaction state.
 *
 * Kept in their own header so that components and the style resolver can both
 * reference these enums without pulling in the full `Layout.hpp`.
 */

#include <cstdint>

namespace ZenitUI
{
    /** \addtogroup grp_core
     *  @{
     */

    /**
     * \enum LayoutType
     * \brief Positioning strategy applied to a Layout node's direct children.
     *
     * Determines how `Layout::measure`, `Layout::arrange` and the flex-flow
     * helpers interpret their children.
     *
     * \sa Layout
     */
    enum class LayoutType : uint8_t
    {
        Stack,      ///< Children overlap each other; Z-order controls paint order.
        Vertical,   ///< Children flow top-to-bottom (column flex semantics).
        Horizontal, ///< Children flow left-to-right (row flex semantics).
        Grid        ///< 2D CSS-style grid layout (`grid-template-columns` / `grid-template-rows`).
    };

    /**
     * \enum UIState
     * \brief Interaction state computed per node and consumed by the style
     *        resolver to select pseudo-class overlays.
     *
     * The state is recomputed every frame in `InputController::computeNextState`.
     * Transitions between states drive the `:hover`, `:pressed` and `:disabled`
     * pseudo-classes in the theme stylesheet.
     *
     * \sa InputController
     * \sa StyleResolver
     */
    enum class UIState : uint8_t
    {
        Idle,       ///< No interaction is active.
        Hover,      ///< Pointer is currently over the node.
        Pressed,    ///< A pointer button is held down on the node.
        Disabled    ///< The node is logically disabled (`config.enabled == 0`).
    };

    /**
     * \enum CursorShape
     * \brief Standard OS cursor shapes requested via ZStyle `cursor:` and `IPlatform::setCursor`.
     */
    enum class CursorShape : uint8_t
    {
        Auto,       ///< Inherit or fall back to `Default`.
        Default,    ///< Standard arrow cursor.
        Pointer,    ///< Pointing hand (buttons, links, interactive controls).
        Text,       ///< I-beam (editable text fields).
        Move,       ///< Four-way move cursor.
        Grab,       ///< Open hand (draggable item).
        Grabbing,   ///< Closed hand (active drag).
        ResizeEW,   ///< Horizontal resize (`ew-resize`, `col-resize`).
        ResizeNS,   ///< Vertical resize (`ns-resize`, `row-resize`).
        ResizeNESW, ///< Diagonal NE-SW resize (`nesw-resize`).
        ResizeNWSE, ///< Diagonal NW-SE resize (`nwse-resize`).
        NotAllowed, ///< Forbidden / disabled action (`not-allowed`).
        Crosshair,  ///< Precision crosshair (`crosshair`).
        Wait        ///< Busy / loading indicator (`wait`, `progress`).
    };

    /**
     * \enum TextDirection
     * \brief Inline / layout writing direction for Bidi text and RTL layout mirroring (§6.2).
     */
    enum class TextDirection : uint8_t
    {
        Auto, ///< Infer paragraph direction from first strong Bidi character (fallback LTR).
        LTR,  ///< Explicit left-to-right direction.
        RTL   ///< Explicit right-to-left direction.
    };

    /** @} */
}