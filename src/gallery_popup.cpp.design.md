# Expanded gallery grid and cancellation boundary

Gallery::popup validates 1..8 preferred columns, then computes a screen-bounded grid
using retained authored widths. A native borderless GridPopup owns Fl_Scroll with
vertical overflow. The actual native items move into that viewport; callbacks,
caption, checked state and context are never cloned. Original Gallery::layout skips
item geometry while popup_ is active. Exit restores strip parenting, original widths
and current selection visibility, preserving explicit host/editor focus where set.
Opening/canceling invokes no item callback. GalleryItem activation closes after its
normal command. Legacy Fl_Button activation retains its native callback and does not automatically
dismiss; those hosts may hide their popup window or use Escape/outside cancellation.

GridPopup arrow navigation moves focus in grid order and exposes vertically hidden
rows. Native item Enter/Space applies the host action; Escape dismisses the window.
A current selected item is initially focused. The same grid can open inside a
compact group's modal panel; dismissing only the grid restores the outer modal.
Managed owners/items must remain alive and not be reparented during popup(). Only
one gallery popup is supported at a time; no nested gallery grids.

FLTK Fl.cxx rejects outside pushes to modal windows before ordinary event handlers.
PopupDispatch therefore installs a scoped pre-dispatch hook for this concrete
outside-click requirement. It consumes a push outside the current grid, preventing
an unintended underlying command, and closes on native window focus loss. Every
other event chains the original host dispatch function (or Fl::handle_). Native
menu grabs and other nested modals bypass dismissal. Destruction restores the exact
previous hook before parent restoration, including an exception exit. Hosts must
not replace the global dispatcher while this synchronous popup is active. There
is no grab, worker, persistent hook, external input injection or document state.

Native tests verify real Escape, outside-click cancellation, focus-only Down,
Enter exactly once, host dispatch chaining/restoration, original widths/ownership,
selected state, and opening/dismissing a grid inside a compact panel. Actual app
smoke invokes the expander, checks all six same items, cancels without a new revision,
applies Quote and undoes it. Light/dark popup captures are reviewed. Full Word
menus, document hover previews and accessibility/platform parity are not claimed.

## Context actions and list membership, 0.4 (2026-12-02)

Only visible member flags contribute buttons to grid bounds/order. An all-hidden gallery returns without opening a native modal. Exit reparents all managed items and reapplies flags after clearing popup_, preserving hide/show changes made by a context action.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
