# Native ribbon contracts

Synthetic native windows exercise actual FLTK construction, callbacks and keyboard
dispatch. A destructor-counting button detects double ownership/leaks. Temporary
caption strings must remain valid after factory return; native toggle, disabled
state and callback context survive reparenting. Invalid placement/ancestor cycles
reject without changing the control owner.

Right-key payloads use native Fl_Tabs::handle and restore event globals. Navigation
reaches an overflowing final tab. Context hiding removes a selected tab, retains
its stable owner, rejects selecting it and restores its original order when enabled.
Narrow overflow reveal exposes the final control; wide resize clears stale offsets.
Collapse hides content and moves a deliberately focused child to the header; native
page navigation expands it and retains control values. Hidden contextual pages also
die with the ribbon. No clipboard, document, recovery, preference or external file.

This tests native event payloads and behavior on Windows, not a screen-reader,
real keyboard delivery on every OS or complete accessibility/key-tip coverage.

## Composition and responsive panels

A second synthetic window tests automatic two/three-row geometry and failed full
column insertion without owner changes. Split main and menu contexts are separate;
a timed Escape dismisses the actual native menu without invoking either action.
Gallery keyboard-focus overflow is revealed. Priority compacts Styles before Commands.
A timed panel action checks that the real group/action live under the modal window,
then dismisses it; another opening exercises native Escape with no command. Reopening/
widening preserves native choice/toggle values and exactly-once destruction. Event
globals/timers are restored. The same contract runs from an installed consumer.

## Expanded preview grid

Overflow items now instantiate GalleryItem and retain native focus/callback behavior.
Timed probes run a real grid: Down moves focus without a command; Escape and a
synthetic outside native event cancel; Enter on the last item invokes exactly once.
The host's non-null event dispatcher is chained and restored, original item widths
and strip parenting survive, and a nested grid dismissal retains its compact-group
panel. Event globals/timers are restored. This tests interaction contracts rather
than duplicating the painter or asserting cosmetic pixels.

Pending pointer selection is restored on hide/deactivation, and releasing outside
a tile cancels its activation. A synthetic press followed by Escape verifies that
no selected value or command remains after cancel.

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

## Dialog launcher contract

The fixture instantiates the public DialogLauncher, installs it in a group's
caption corner and verifies native ownership/16-pixel placement and one callback.
The independently installed build proves the new public symbol links. Glyph and
section-caption appearance are reviewed in actual light/dark Typelior captures;
tests do not duplicate the cosmetic drawing formula.

## Compact layout profile, 0.3

The 0.3 fixture shortens manual content and checks actual column geometry,
callback preservation, caption/overflow clearance and compact restoration. Geometry
assertions cover the public placement contract, not cosmetic pixel formulas.

The split fixture now transfers a supplied native menu, verifies that its identity,
parent and flat box survive, and exercises the same real menu cancellation and
independent action callback as before. Default composition remains used by examples.

A specialized native-menu subtype receives Alt+Down through SplitButton::handle
without an item-list popup. Existing native split cancellation still qualifies the
fallback. Caption baseline/size are visually reviewed in actual host captures.

## Context actions and list membership, 0.4 (2026-12-02)

Additional contracts distinguish right-click push/drag/release, Menu and Shift+F10 from primary activation; chosen context actions close/restore expanded galleries. Membership changes during a popup survive restore, hide/show retain identity/value/callback and unknown-item operations reject. Existing native ownership/keyboard/overflow tests remain.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.

## Independent action/menu state (2026-12-04)

Extend the specialized-menu keyboard contract: a disabled menu receives no Alt+Down, while an enabled menu still receives it beside a disabled primary action. Existing native popup, parenting, gallery, focus and compact-panel cases remain.
