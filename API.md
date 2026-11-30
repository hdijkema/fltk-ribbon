# fltk-ribbon 0.1 API

Header: `<fltk_ribbon/ribbon.h>`. Target: `fltk-ribbon::fltk-ribbon`.
Requires C++17 and FLTK 1.4.5; no CSS, SVG decoder or document engine.

```cpp
auto* ribbon = new fltk_ribbon::Ribbon(0, 28, 900);
auto& home = ribbon->add_page("&Home");
auto& clipboard = home.add_group("Clipboard");
clipboard.collapse_priority(10);
auto& large = clipboard.add_column(72);
auto* paste = new Fl_Button(0, 0, 1, 1, "Paste");
paste->callback(host_paste, host_context);
auto* split = new fltk_ribbon::SplitButton(*paste);
split->menu().add("Paste plain text", 0, host_paste_text, host_context);
large.add_control(*split, 3);
auto& small = clipboard.add_column(80); // Three small rows.
small.add_control(*new Fl_Button(0, 0, 1, 1, "Cut"));
small.add_control(*new Fl_Button(0, 0, 1, 1, "Copy"));
ribbon->layout();
```

Column layouts use one, two or three rows: `add_column(width, 2)` gives two 37-pixel
controls; the default is three 24-pixel rows. A control's span must fit remaining
rows. Three default rows form one 76-pixel large control. Group width is derived
from columns. `launcher(button)` adds an optional caption-corner native action
after columns. Manual `add_group(caption,width)` plus content-band `add_control`
remains supported; do not mix the two placement modes within one group.

SplitButton retains the real host Fl_Button. Main click invokes only its callback;
arrow/Alt+Down opens the native Fl_Menu_Button. Large arrows are below the action,
small arrows beside it (`large=false`). Use `action()`/`menu()` for native state,
translation and item callbacks. Menu Escape/outside dismissal follows native FLTK.

Gallery is a horizontal native scroll of host preview buttons: create one, place
it in a column and call `add_item(button,width)` (32..512). Hosts supply caption,
font/image, checked state and exclusive-selection policy. The gallery reveals
focused previews after native events and clamps offsets on widening.

`collapse_priority(n)` opts a group into compaction; higher nonnegative priorities
collapse first, rightmost on ties. Negative (default) keeps manual groups unchanged.
Compact groups occupy 90 pixels and open their same controls in a bounded modal
panel. Close/Escape dismiss without an action. Commands execute immediately through
their normal callback and host history; reopening retains state. Outside clicks are
blocked by modal FLTK; modeless outside-click dismissal remains later work. If even
compact groups do not fit, horizontal scrolling preserves reachability.
`Page::compact(group)` queries current state; `open(group)` supports explicit open;
`reveal(control)` exposes its visible control or compact trigger without invoking it.

FLTK owns transferred heap widgets. Factory references remain borrowed until ribbon
destruction. Factories copy captions and restore the host's construction context.
Do not delete/reparent managed objects or call inherited clear(). Keep all managed
objects alive through Page::open; callbacks must not destroy/reparent them. Host
images, menu data, tooltips and callbacks follow normal FLTK lifetime rules. All
operations, callbacks and destruction run on the GUI thread.

`available(page,false)` retains contextual controls outside native tab enumeration;
true restores original order. Foreign pages/groups reject. `select(page)` requires
availability and invokes no synthetic callback. Native page changes, availability
and collapse report through Ribbon's ordinary callback. `collapsed(bool)` changes
height to `preferred_height()` (30/166); hosts resize the workspace in that callback.
Selecting a tab expands a collapsed ribbon. `tabs()` lends native focus access.

Apply ordinary native properties or optional CSS, then `layout()`. Hosts own labels,
translation, document commands, enabled/checked/mixed state, icons, undo and storage.
See [architecture](docs/ARCHITECTURE.md), [source modules/build](docs/DEVELOPMENT.md)
and [foundation decision](docs/adr/002-ribbon-foundation.md). Windows source/installed
contracts are qualified; full Office appearance, key tips, screen-reader support,
virtualized galleries and other platforms remain open.
