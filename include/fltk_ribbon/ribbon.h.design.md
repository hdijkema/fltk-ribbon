# Public native ribbon contract

The C++17 header exports Ribbon, Page, Group, Column, SplitButton and Gallery.
Link fltk-ribbon::fltk-ribbon; FLTK 1.4.5 is the only required dependency. All
construction, callbacks, layout, mutation and destruction occur on the GUI thread.
Factories copy captions and return borrowed stable references. FLTK parenting owns
transferred heap controls. Do not delete/reparent managed children, call inherited
clear(), or destroy a ribbon while its group panel is open. Host action callbacks,
menu items, images and tooltips retain ordinary FLTK lifetime rules.

Ribbon owns tabs and retained contextual pages. add_page/select/available/collapsed
retain the original native tab/focus/callback contracts. Native page changes,
availability and collapse report through its ordinary callback; select does not
synthesize one. Hosts use preferred_height() (166/30) to resize their workspace.

Page::add_group(caption,width) retains fixed/manual placement; the caption-only
overload starts an automatic group at width 24. Group::add_column(width,rows)
accepts widths 24..1024 and rows 1..3, deriving a maximum 4096-pixel expanded width.
Column::add_control(control,span) requires available rows and transfers only after
validation. Do not mix Group manual placement with columns. Call layout after
construction or label/theme changes. launcher adds a native caption-corner button;
add it after columns. The group height is 108, including caption/separator.

Group collapse_priority >= 0 opts into responsive compaction; highest collapses
first, rightmost on ties. Negative is the compatible default. Compact slots use
90 pixels; native scrolling retains reachability if even compact slots do not fit.
Page::compact rejects foreign groups. reveal scrolls descendants/compact triggers
without invoking them. open on a compact group opens the same controls in a bounded
modal panel and restores the parent on exit. Close/Escape cancel presentation only;
commands run immediately and remain the host's undo responsibility. Outside-click
dismissal is not implemented. Callbacks must keep all managed ribbon objects alive.

SplitButton takes a host heap Fl_Button, with separate native menu/action children.
Large layout puts its menu arrow below; small layout places it beside the action.
Native menu cancellation invokes no action. Alt+Down opens the menu. The host owns
menu semantics/translation and must retain its item context. Gallery takes native
preview buttons with widths 32..512, horizontally scrolls/reveals them and preserves
values; the host controls exclusivity, preview fonts and labels.

No document/style/font database or command registry is introduced. CSS and SVG
rendering are optional host concerns. Windows source/installed contracts and actual
Typelior light/dark/narrow/panel captures qualify this slice. Office visual parity,
key tips, virtualized font galleries, full accessibility and other platforms remain
open. See API.md for a consumer example and docs/adr/002-ribbon-foundation.md for
reuse decisions, including why fltk-cell is not a layout dependency.
