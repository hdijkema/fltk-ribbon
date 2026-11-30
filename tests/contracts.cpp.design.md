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
