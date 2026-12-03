# Group and ribbon ownership/layout

Group owns native controls or automatically measured Column children. Manual
add_control validates its 76-pixel content rectangle before reparenting. add_column
rejects mixing manual and automatic placement, validates width/row count and grows
the expanded group width from its actual columns. FLTK group movement translates
the children; a final Ribbon::layout places groups after construction. An optional
native launcher sits beside the caption and retains its host callback. draw adds
only caption/separator; controls perform their own native drawing.

Ribbon wraps Fl_Tabs with native overflow pulldown and callbacks. Page objects are
stable. available transfers contextual pages between the tabs and hidden outer
owner, restoring the original available-page order. Focus inside a hidden context
moves to the header. Other editor focus is untouched. select does not synthesize
an action callback. The implementation of Page is in page.cpp; reusable controls
are in controls.cpp, keeping their lifetime and interaction boundaries visible.

collapsed captures child focus before hiding content, sets preferred height to
30/166 and reports the change to the host. Native tab interaction re-expands the
ribbon. layout retains the 30-pixel header and pane selection background. handle
lets native FLTK dispatch first, then reveals focused page controls. Translation
and theme changes are host property updates followed by layout, not document edits.
All operations and callbacks run on the GUI thread. No worker, storage, CSS, SVG
or document dependency exists in the library. Native/installed contracts cover
parenting, callbacks, keyboard tabs, context order, focus, overflow and collapse.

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

## Caption hierarchy, 0.2.1

Group::draw reduces its previous derived section-caption size to about 80%, with
rounding and an 8-pixel minimum. The calculation still starts at the host's label
size. Geometry, caption band, controls, tab labels and gallery text do not change.
The companion DialogLauncher in controls.cpp gives optional caption-corner actions
one consistent mark. Actual Typelior light/dark output is visually checked rather
than locking this reversible typography choice into a formula-mirroring test.

## Compact layout profile, 0.3

The 0.3 profile uses a 64-pixel content band, 88-pixel groups and 130-pixel expanded
ribbon, plus only a required overflow scrollbar. Header/collapsed height stays 30.
Captions/launchers share one fixed bottom baseline. Manual controls must fit 64
rather than 76 pixels; callers shorten older 72-pixel tools/two 32-pixel rows.

Group owns its caption drawing and sets FL_ALIGN_INSIDE to prevent parent outside-
label painting. The caption is horizontally centered over the whole section;
its shared vertical band and typography remain unchanged. This removes stray
caption ink at the page edge and avoids a launcher-dependent horizontal offset.

Group follows native child-damage handling: a child-only update does not clear the
whole section background or repaint its caption. Unchanged neighboring controls
therefore remain visible during menu/button hover and input refresh.

## Caption baseline, 0.3.2

Section text uses 90% of the former derived size (rounded, minimum 8). Its explicit
baseline is group bottom minus 9, matching the DialogLauncher glyph's lower stroke.
Clipping confines the centered text to its caption band. Group/column/header heights
remain 88/64/30 and expanded height 130. This supersedes the earlier 80% refinement.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
