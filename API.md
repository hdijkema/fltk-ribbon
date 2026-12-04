# fltk-ribbon 0.3 API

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

Column layouts use one, two or three rows: `add_column(width, 2)` gives two 31-pixel
controls; the default is three 20-pixel rows. A control's span must fit remaining
rows. Three default rows form one 64-pixel large control. Group width is derived
from columns. `launcher(button)` adds an optional caption-corner native action
after columns. Manual `add_group(caption,width)` plus content-band `add_control`
remains supported; do not mix the two placement modes within one group.

SplitButton retains the real host Fl_Button. Main click invokes only its callback;
arrow/Alt+Down opens the native Fl_Menu_Button. Large arrows are below the action,
small arrows beside it (`large=false`). Use `action()`/`menu()` for native state,
translation and item callbacks. Menu Escape/outside dismissal follows native FLTK.

Gallery is a strip of preview tiles with fixed previous/next/expand arrows. Use
GalleryItem for a flat sample and a separate caption:

```cpp
auto& styles = home.add_group("Styles");
auto& column = styles.add_column(300);
auto* gallery = new fltk_ribbon::Gallery(0, 0, 300, 64);
column.add_control(*gallery, 3);
auto* item = new fltk_ribbon::GalleryItem(0, 0, 1, 1, "Heading 1");
item->preview("AaBbCc", FL_HELVETICA_BOLD, 20);
item->callback(host_apply_style, host_context);
gallery->add_item(*item, 88);
```

The caption/sample are copied. Caption uses ordinary label font/size; sample uses
the specified valid native font and size 1..96. Hosts supply actual selection via
value(), theme colors, translation and commands. Hover/focus/selected add a flat
frame; there is no raised command-button painting. These are illustrative samples,
not a built-in document style/shaping model. Legacy Fl_Button items remain accepted.

expander() lends the native expand button for tooltip/translation. popup(columns=5)
opens the same items in a bounded grid (preferred columns 1..8). Arrow navigation
moves focus; Enter/Space on GalleryItem activate and close. Escape, outside click
or native focus loss dismiss without a command. The grid preserves original strip
widths/parenting and may scroll vertically. reveal(item) exposes host-selected items
without invoking them. scroll()/xposition() lend explicit native viewport access.

The grid runs synchronously on the GUI thread. Keep owners/items alive and do not
reparent/delete them or replace the host event dispatcher during popup(). A scoped
adapter chains/restores it for outside dismissal, bypassing native grabs/nested
modals; only one gallery grid can open at a time. It works inside compact group
panels without dismissing the outer panel. Gallery now derives from Fl_Group rather
than Fl_Scroll: rebuild static consumers and request version 0.2.0.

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
height to `preferred_height()` (30 collapsed, 130 expanded plus a native scrollbar only
when the selected page still overflows); hosts resize the workspace in that callback.
Selecting a tab expands a collapsed ribbon. `tabs()` lends native focus access.

Apply ordinary native properties or optional CSS, then `layout()`. Hosts own labels,
translation, document commands, enabled/checked/mixed state, icons, undo and storage.
See [architecture](docs/ARCHITECTURE.md), [source modules/build](docs/DEVELOPMENT.md)
and [foundation decision](docs/adr/002-ribbon-foundation.md). Windows source/installed
contracts are qualified; full Office appearance, key tips, screen-reader support,
virtualized galleries and other platforms remain open.

See [ADR-003](docs/adr/003-preview-gallery.md) for native source inspection and the
preview/grid API decision. Gallery-grid outside dismissal does not change the
older compact-group panels, which still require Close/Escape.

Ribbon::layout fits height and reports real geometry changes. This also applies
to select(page) when its fitted height differs; no action is synthesized. Constructor
height is an initial value. Call layout after construction/translation/theme edits.

## DialogLauncher and section captions, 0.2.1

```cpp
auto* settings = new fltk_ribbon::DialogLauncher(0, 0, 16, 16, "Paragraph settings");
settings->callback(host_paragraph_settings, host_context);
paragraph.launcher(*settings); // After adding columns; group takes heap ownership.
```

This is a native Fl_Button with a font-independent corner/diagonal settings mark.
The optional constructor text becomes a copied tooltip, not a painted label.
Inherited callbacks, shortcuts, activation, colors and box properties remain native.
The host opens and owns its dialog. CSS wrappers may style the base box; the ribbon
has no CSS dependency. Hover/focus/press and inactive ink follow native properties.

Group section captions now use approximately 80% of their previous derived size,
rounded with an 8-pixel minimum. Host label size remains the input; action-button,
tab and gallery-item text is unchanged. Existing launcher(Fl_Button&) remains valid.
See [ADR-004](docs/adr/004-dialog-launcher-and-caption-hierarchy.md).

## Compact layout profile, 0.3

Content is 64 logical pixels; Group is 88; expanded Ribbon is 130 plus only an actual
overflow scrollbar. Header/collapsed stays 30. Two-row Column controls are 31 at 33
pitch; three-row controls 20 at 22 pitch. Three-row spans fill 64.

Migration: shorten manual 72-pixel tools to at most 64; two 28-pixel rows at offsets
0/33 fit. Composed nonresizable groups need their inner controls resized explicitly.
Ownership/events/compaction remain native. Request 0.3.0 and rebuild. See
[ADR-005](docs/adr/005-compact-content-band.md).

## Styled menu composition (0.3.1)

SplitButton(Fl_Button& action, Fl_Menu_Button& menu, bool large = true) transfers both
heap controls to the group. Their own callbacks, theme subclasses, items and values
are retained. The existing action/large constructor remains available and creates
an ordinary native menu. Ribbon depends only on FLTK; hosts may supply CSS wrappers.
Section captions have one centered owner rather than a second outside group label.

## Caption baseline and specialized menus (0.3.2)

Section captions now use 90% of their previous derived size, superseding 80%.
The baseline meets the DialogLauncher glyph's lower stroke; geometry remains fixed.
SplitButton offers Alt+Down to the supplied menu's virtual handle first, falling
back to the ordinary native popup when unhandled. A specialized chooser may retain
native arrow painting with different popup content, without a ribbon dependency.

## Gallery context and membership, 0.4

GalleryItem::context_menu accepts std::function<bool(GalleryItem&)>; right-click,
Menu and Shift+F10 call it without primary activation. Return true after choosing
an action to dismiss the expanded grid. Queue structural mutations until popup
return. list_row(true) draws a flat caption or borrowed native image; the host must
keep that image alive. Gallery::visible(item,bool) retains objects/callbacks while
changing strip/grid membership; unknown items throw, hidden reveal is silent.
Membership changes close an active grid safely. Rebuild native static consumers.
See [ADR-006](docs/adr/006-context-and-membership.md).

## Split-menu keyboard state (0.4.1)

Alt+Down opens/delegates only when the menu child is active. The primary action
may be disabled independently (for example Split table at row one while Join is
valid). Ordinary native callback/ownership and compact-group behavior is unchanged.
