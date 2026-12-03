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

## Version 0.2 preview gallery

GalleryItem adds copied sample text with an independent font/size and small caption.
It paints flat preview tiles and uses native focus/selected/callback semantics;
Enter/Space activate and dismiss a grid, while hover paints only. Gallery now
composes a scroll strip and fixed paging/expand arrows as an Fl_Group. This public
base change is deliberate: rebuild static consumers and use scroll()/xposition()
for explicit native viewport access. The package minor version is 0.2.0; installed
consumers request 0.2 so an old 0.1 SDK cannot be mistaken for the updated API.

popup(columns=5) shows the same items in a bounded grid, with original widths/owner
restored afterward. Escape/outside click/focus loss dismiss without a synthetic
activation. Native grid arrows move focus only. popup is synchronous, GUI-thread,
non-nested, and requires owners/items alive. A scoped event-dispatch adapter chains
and restores the host; the host must not replace its dispatcher during the popup.
Native submenu grabs/nested modals are preserved. These grid rules are distinct
from the older compact-group panel, which still uses Close/Escape without outside
click dismissal. reveal(item) supports host-selected visibility. See ADR-003.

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

## DialogLauncher, 0.2.1

DialogLauncher is an ordinary Fl_Button with a small drawn corner/diagonal mark.
The constructor's optional label becomes a copied tooltip; button text stays empty.
Use inherited callback, shortcut, activation and theme properties on the GUI thread;
Group::launcher takes its heap ownership after columns, as for any native button.
The host decides which dialog to open. No modal behavior or document command is
built in. CSS wrappers may style the native box without changing the icon.
Group captions use 80% of the former derived font size, rounded with an 8-pixel
minimum; button/tab/gallery text is unaffected.

## Compact layout profile, 0.3

The 0.3 placement profile uses content/group/expanded sizes 64/88/130 logical
pixels. Header/collapse stays 30. Manual controls must now fit 64; callers rebuild
and update layout. Native callback/ownership APIs remain unchanged.

## Styled native menus, 0.3.1

SplitButton(action, menu, large) adopts both supplied heap controls without cloning
or callback forwarding. This permits a CSS-wrapped Fl_Menu_Button while the ribbon
stays independent of CSS. The original constructor still supplies a native menu.
Group captions are centered across their group and marked inside so FLTK parents
do not also paint them as outside labels. Header geometry documents 64/88/130.

Version 0.3.2 keeps all signatures and 64/88/130 geometry. Captions use 90% size
and a baseline matching the launcher's bottom stroke. Specialized menu subtypes
receive Alt+Down before native fallback, permitting independent palette components.

## Context actions and list membership, 0.4 (2026-12-02)

GalleryItem gains a copied context hook, separate from activation, and optional caption/image list-row painting. Gallery membership flags retain host objects and callbacks. The host owns images/menu actions and defers structural edits until popup return. GUI thread only; no document/database dependency.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
