# Responsive page and expanded-group panel

Page owns an inset native horizontal Fl_Scroll. Each entry references one real
Group and a separate compact trigger; both are FLTK-owned. Group widths describe
expanded presentation. layout begins with every group expanded, then compacts the
highest nonnegative collapse priority (rightmost on a tie) until the page fits.
A compact slot takes 90 logical pixels. Negative priority and widths at most 90
retain expanded presentation. Native scrolling remains the fallback below the
minimum width. Widening restores groups and clamps obsolete scroll offsets.

Compact triggers copy the current group caption/theme at layout. Hiding a focused
expanded group transfers focus to its now-visible trigger. reveal maps hidden
controls to that trigger instead of scrolling stale expanded bounds. No application
command runs during resize, reparenting, reveal or translation/theme layout.

open runs a bounded native modal Panel, with a horizontal Fl_Scroll if its group
is wider than the screen work area. The same Group is temporarily reparented into
that panel; open_ prevents status-driven Page::layout from relocating it. Native
choices, menus, inputs and nested dialogs keep their real objects/callbacks.
Close/Escape dismiss without synthesizing an action. Commands may publish edits
immediately, using the host's own history; closing does not undo them. Reopening
retains current values. A command that deliberately focuses the editor can close
the panel after its native release/keypress; ordinary dismissal returns to the
trigger. Restoration returns the group to its scroll owner on normal/exception
exit before the stack panel destroys its children. No clone owns a second state.

The host must keep the ribbon/page/group alive during open; callbacks must not
clear/destroy/reparent managed ribbon objects. It must not synchronously open
another panel on the same page. This first panel uses Close/Escape rather than
outside-click dismissal; modal FLTK blocks clicks in other windows. No global
event-dispatch replacement or mouse grab is installed, preserving nested native
menus/dialogs. Modeless menu-like dismissal is a future interaction improvement.

Native tests cover collapse priority, expand/retained values, actual panel action,
Escape, ownership and exact destruction. Typelior smoke changes its real font
choice from the compact panel and undoes the resulting canonical edit. Actual
wide/narrow/light/dark and panel captures are inspected on Windows. Other OS/DPI
combinations and screen readers remain unqualified.

## Fitted ribbon height (2026-11-30)

Expanded height is now 150 logical pixels. Page::layout records horizontal overflow
remaining after group compaction. Ribbon adds only the actual native scrollbar
height when needed (local override or FLTK default); collapsed height stays 30.
layout fits the selected page and notifies the host on a real height change.
Native selection/availability avoid duplicate callbacks. A programmatic select
still invokes no action callback, but a changed fitted height notifies geometry.
Constructor height is an initial value; layout normalizes it to preferred_height.

This removes 16 unused bottom pixels in the ordinary layout while preserving
caption/scrollbar clearance for overflow. Native contracts check both widths and
collapse/expand. Source/installed ribbon tests pass 1/1; Typelior suites 13/13 each.
No document model/layout/recovery data changes.

## Compact layout profile, 0.3

Expanded groups use height 88; compact triggers use 64; popup groups retain that
same profile inside a reduced 146-pixel panel. Captions agree after compact/normal
restoration. Native scroll/compaction policy and borrowed lifetime remain unchanged.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
