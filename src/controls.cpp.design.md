# Native column, split action and gallery composition

Column is a nonresizable Fl_Group with one, two or three rows in a 76-pixel band.
add_control validates row span/capacity and ancestor cycles before parenting, then
uses a two-pixel gap and updates FLTK's initial geometry. Group owns its columns;
columns own controls. One three-row span is a large control; two-row columns give
two 37-pixel controls. No command or widget value is copied.

SplitButton retains an externally created heap Fl_Button as the main action and
adds Fl_Menu_Button for its separate menu. resize puts a large action above a
20-pixel arrow or a small action beside it. Main/arrow callbacks remain separate.
Alt+Down opens the native menu; Space on its arrow uses native FLTK handling.
Cancellation, submenu grabs, labels and item callbacks follow Fl_Menu_Button. The
host supplies menu translations, image ownership, enablement and action state.

Gallery now composes a native Fl_Scroll strip and a fixed right-hand stack of
previous/next/expand buttons. This keeps the arrows stationary while items move.
Native scrolling/clipping uses no scrollbar chrome; the arrow callbacks move the
strip and layout clamps offsets/enables only available directions. Each item width
is stored independently from temporary popup geometry. reveal serves native focus
and host selection without invoking commands. GalleryItem is the optional flat
sample/caption tile; legacy Fl_Button items remain accepted. popup/grid lifetime
and dismissal live in gallery_popup.cpp, sample drawing in gallery_item.cpp.

All operations are GUI-thread only. There is no SVG/CSS/document dependency. Source
and installed contracts cover native callbacks, capacity, menu/grid cancellation,
overflow, expansion and retained values. This is not a document style registry,
virtualized font list or canonical font-preview renderer.

## Consistent dialog launcher

DialogLauncher delegates press/keyboard/callback handling and base-box painting to
Fl_Button. It tracks hover for a quiet native flat-box highlight; a custom/CSS box
retains its own hover/active styling. A clipped line mark draws an open corner and
southeast arrow using active label ink or the native inactive color, independently
of fonts, SVGs or Unicode glyphs. Native focus indication remains. The optional
constructor text is a tooltip. The host owns the action and all dialog lifetime.

## Compact layout profile, 0.3

Column spans 64 logical pixels. Two rows give 31-pixel controls at 33-pixel pitch;
three rows give 20 at 22 pitch. Three-row spans fill 64. Native ownership/callbacks
stay unchanged. Hosts composing nonresizable subgroups must also resize their
actual children; resizing only the parent cannot update those inner controls.

## Host-supplied native menu, 0.3.1

The original SplitButton constructor delegates to an overload taking the host's
actual Fl_Menu_Button. Both controls transfer to the split group; existing values,
callbacks and theme wrappers survive. The ribbon supplies no CSS dependency or
replacement popup. Ownership/cancel tests use a supplied native menu explicitly.

Alt+Down first dispatches to the supplied menu's virtual handle; a specialized
chooser can open its palette without a native menu-item list. If unhandled, the
ordinary Fl_Menu_Button popup remains the fallback. No dependency on colorchooser
or document engines is introduced. Native contracts exercise both paths.

## Context actions and list membership, 0.4 (2026-12-02)

Gallery::visible validates membership and changes a host UI flag. A popup membership change closes the grid and defers physical parenting/geometry to its restore path. Strip measurement skips hidden items; reveal of a known hidden item is silent. Objects remain gallery-owned for later restoration.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.

## Independent action/menu state (2026-12-04)

Alt+Down checks the supplied menu active state before dispatching or falling back to popup(). This prevents native/specialized disabled menus from opening. The menu can remain active beside an inactive primary action; callbacks/ownership/geometry stay unchanged.
