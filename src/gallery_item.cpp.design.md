# Flat gallery preview item

GalleryItem reuses Fl_Button keyboard, pointer, focus, callback and selected-value
behavior, with an independent flat draw implementation. It copies its caption and
preview text; preview accepts a native FLTK font and 1..96 pixel size. Invalid size
rejects before replacing existing content. No style/document/font database exists
in this component. Caption and sample have separate font/size and clipped regions.
There is no raised button border: hover/focus/selection adds a themed frame, and
selected/hover backgrounds mix ordinary widget colors. Native focus is visible.

handle retains native input and adds Enter activation alongside Space. A native
release/activation dismisses the owning Gallery popup after the host callback.
A Fl_Widget_Tracker prevents member access if a standalone callback deletes the
item. Managed gallery callbacks must still retain the gallery/items throughout
popup(), as documented. Hover changes painting only; it does not invoke a command
or apply a live document preview. Caption translation uses ordinary copy_label.

Gallery records a borrowed owner pointer when adding a preview item. FLTK parenting
owns the item, including during temporary grid reparenting. The host supplies a
selected value and may choose illustrative typography or a richer future renderer.
Typelior currently maps its six preset families/weights/sizes to native UI samples;
these are illustrative, not canonical document-font/render fidelity claims.
Native source/installed contracts and actual light/dark/grid captures qualify the
current interaction. Other OS/accessibility/fully arbitrary preview content remain
outside this slice.

Pending pointer selection is restored on hide/deactivation, and releasing outside
a tile cancels its activation. A synthetic press followed by Escape verifies that
no selected value or command remains after cancel.

## Context actions and list membership, 0.4 (2026-12-02)

Context hooks consume right-button push/drag/release plus Menu and Shift+F10 without native primary activation. Fl_Widget_Tracker protects callbacks that remove their anchor; a chosen action dismisses the owning grid. List rows draw a clipped caption/native image with ordinary selection/hover/focus framing.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
