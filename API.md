# fltk-ribbon 0.1 API

Public header: `<fltk_ribbon/ribbon.h>`. CMake target:
`fltk-ribbon::fltk-ribbon`. Requires C++17 and FLTK 1.4.5; no CSS or document engine.

```cpp
auto* ribbon = new fltk_ribbon::Ribbon(0, 28, 900);
auto& home = ribbon->add_page("&Home");
auto& clipboard = home.add_group("Clipboard", 160);
auto* paste = new Fl_Button(0, 0, 1, 1, "Paste");
clipboard.add_control(*paste, 0, 0, 66, 72);
paste->callback(host_paste, host_context);
```

FLTK parenting owns heap controls, groups and pages. Factory references are borrowed
until ribbon destruction. The factories copy captions and restore the caller's
current FLTK group. Do not separately delete/reparent managed objects or invoke
inherited clear(). Host-provided tooltips/images obey ordinary FLTK lifetime rules.

Use add_control's content-band coordinates (width-12 by 76) for large buttons,
small rows, inputs, choices or other ordinary controls. Invalid placements reject
before reparenting. Groups preserve measured widths. Page::reveal exposes a child
in horizontal overflow without invoking it. Native tabs use overflow pulldown and
mnemonics/keyboard navigation. The ribbon reveals focused controls after handled
events; direct programmatic focus changes may call reveal explicitly.

Ribbon::available(page, false) removes a contextual page from native tab selection
while retaining controls/state; true restores its original order. select changes
the current available page without an artificial callback. Native selection,
availability and collapse report through the ribbon's ordinary callback.

collapsed(true/false) changes height to preferred_height(), 30/166. Hosts may adjust
their workspace in the callback. Content is hidden while collapsed; selecting a
native tab expands it. tabs() lends native focus/interaction access. All methods,
destruction, callbacks and styling run on the GUI thread.

Apply standard FLTK colors/labels, optionally through fltk-css, then call layout().
Only the host decides enabled/checked/value state, translation, document commands,
history and persistence. Custom key tips, accessibility adapters, a gallery widget,
dynamic page destruction and Office parity remain later work.
