# ADR-003: Flat previews with an expanding native gallery grid

Status: accepted and implemented. Date: 2026-11-30.

## Make or Reuse Open Source

The owner's Word references show formatted preview tiles and one expander revealing
a grid, not ordinary command buttons and a separate text choice. Reuse FLTK button
input/focus/callback behavior and scroll/window ownership. Add a compact custom draw
for independent sample/caption regions rather than a second input model. Native
Fl_Menu_Button is suitable for command menus but cannot host this grid of real
preview controls with separate typography and retained state.

Inspected FLTK 1.4.5 Fl_Button.cxx, Fl_Scroll.cxx, Fl.cxx and Fl_grab.cxx. Native
button Space/radio callbacks and scrolling can be retained. Modal outside pushes
are rejected before ordinary handlers; grabs suppress focus changes. A scoped
pre-dispatch adapter meets grid outside-click cancellation while preserving focus,
chaining/restoring the existing host dispatcher and bypassing native grabs/nested
modals. Do not add a persistent dispatcher, another toolkit or document dependency.
The existing general group panel remains unchanged and keeps Close/Escape behavior.

## Decision and API boundary

GalleryItem is a flat native selectable preview with copied sample/caption and
host typography/colors. Gallery composes Fl_Scroll plus fixed previous/next/expand
arrows; the same items temporarily move into a bounded, vertically scrolling grid.
Enter/Space activate normally; Escape/outside click/focus loss cancel without a
command; grid arrows change focus only. Original widths/ownership restore on every
exit. Only one grid is open, and host owners/items/dispatcher must remain stable.

The required Gallery base change from Fl_Scroll to Fl_Group is recorded as version
0.2.0. Native viewport access is explicit via scroll()/xposition(); rebuild all
static consumers. Typelior and the independent consumer request 0.2. Existing
add_item(Fl_Button&) remains supported, with GalleryItem supplying automatic grid
activation dismissal. The host retains checked state, translation and commands.

Typelior exposes all six existing presets in the grid and removes the separate
style Fl_Choice. Native UI samples illustrate family/weight/size; they do not claim
exact shaping with the bundled document faces. Style definitions/inheritance,
live hover reflow and bottom commands such as create/edit style remain future
model/workflow work. No fake unsupported menu actions are added.

## Qualification

Windows native source/installed contracts cover keyboard navigation, Escape,
outside cancel, exactly-once Enter, host dispatcher preservation, width/parent
restoration and nested compact-panel grids. Actual Typelior smoke opens the same
six items in light/dark, cancels without a revision and applies/undoes Quote.
Actual wide/grid captures and production PDF are reviewed. No model/checkpoint/
SQLite change, system clipboard, user data or Word process is involved. These
checks do not qualify other platforms, screen readers or full Word appearance.

Windows Release qualification passes: ribbon source/installed contracts 1/1 each;
Typelior source/installed suites 13/13 each. Latest strip/light/dark/grid/narrow
captures are visually reviewed and the actual embedded-font/Unicode PDF proof
passes. No new C++ compiler warnings were found. This qualifies the current
synthetic workflows, not full Word, other-platform or accessibility parity.
