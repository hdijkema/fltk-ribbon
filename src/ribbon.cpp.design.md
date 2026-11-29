# Ribbon implementation and ownership flow

Group draws native children, then a caption and separator. add_control validates
the content rectangle and rejects ancestor cycles before FLTK reparenting. Default
Fl_Group movement translates children; no duplicate placement/state model exists.

Page wraps an inset Fl_Scroll to keep content away from the native tab border.
add_group temporarily changes the FLTK current group, creates an owned child and
restores the caller's construction context. layout sums fixed widths, clamps stale
scroll positions after expansion and places groups relative to the current scroll.
The first group starts at scroll.x()-offset: adding an extra leading inset caused
native Fl_Scroll to normalize its offset to a negative value. The outer five-pixel
inset already supplies padding. reveal adjusts only horizontal scroll and reuses
layout. resize preserves authored group/control widths and native scrollbar behavior.

Ribbon wraps Fl_Tabs with OVERFLOW_PULLDOWN and native page callbacks. Pages are
stable allocations; availability transfers their parent between tabs and the outer
ribbon. Re-enabling inserts at the original available-page order. A selected hidden
context chooses another available native page. Focus within hidden context moves
to the tabs, while unrelated editor focus remains untouched.

Collapse captures focus before hiding content, since FLTK hide() may clear it.
It changes the ribbon height, hides all scroll content and reports the transition.
Native tab interaction re-expands it. layout preserves the native 30-pixel header,
copies pane background into the pane's selection color and leaves the native tab
selection property to the host theme. A host callback may adjust editor geometry;
selecting another page need not resize or repaint the document.

Fl_Tabs has its own protected take_focus overload, and its inherited focus handling
can enter a child. Deliberate header-focus restoration uses Fl::focus(tabs) directly.
All state/painting is GUI-thread-only; no timers, workers, external state or IO.
tests/contracts.cpp checks callbacks, parenting/destruction, copied labels, native
Right navigation through overflowing tabs, context restoration, scroll reveal/
wide resize and collapsed focus/expansion. The same tests consume the installed SDK.
