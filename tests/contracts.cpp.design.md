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
