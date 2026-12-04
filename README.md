# fltk-ribbon
A ribbon implementation for FLTK.

Reusable native ribbon for Typelior and other FLTK applications. Measured native columns, large/small controls, separate split-button menus,
button galleries and priority-based compact groups are implemented, alongside the
static CMake package, standalone example and source/installed interaction contracts.

The ribbon owns presentation and interaction: pages, groups, controls, resizing,
keyboard navigation and theme hooks. The host application owns actions, document
state, labels/translations, undo and persistence. There is no writer/Typelior
dependency in this reusable component.

See [API and example](API.md), [build/module guide](docs/DEVELOPMENT.md),
[architecture](docs/ARCHITECTURE.md) and [reuse decision](docs/adr/001-native-composition.md).
The library depends only on FLTK 1.4.5 and C++17, with no normal-build downloads.
Typelior supplies light/dark CSS and reusable fltk-toolbar SVG controls, mapping
ribbon/menu/keyboard actions to the same document commands. Native tab overflow,
scrollable groups, retained contextual pages and collapsed mode are included.
Compact groups open the same native controls in a bounded panel with Close/Escape.
Panel outside-click dismissal is not yet implemented. See the
[foundation decision](docs/adr/002-ribbon-foundation.md).
Key-tip overlays, screen-reader qualification and complete Office controls remain
later work. Windows/MSVC Release source and installed contracts pass 1/1 each.

## Preview gallery 0.2

Style-like choices can use flat GalleryItem sample/caption tiles and one expanding
grid, with fixed paging arrows. Enter/Space activates; Escape/outside click cancels.
[API 0.2](API.md) describes the composed viewport and required consumer rebuild;
[ADR-003](docs/adr/003-preview-gallery.md) records native reuse and scope. These
gallery-grid rules do not yet change the older compact-group panel dismissal.

Version 0.2.1 adds a reusable DialogLauncher for consistent caption-corner settings
actions and smaller section captions. It retains native/CSS host properties with
no font-glyph, SVG or CSS dependency. See [API](API.md) and
[decision](docs/adr/004-dialog-launcher-and-caption-hierarchy.md).

Version 0.3 reduces content/group/expanded heights to 64/88/130 logical pixels.
Manual controls and children of nonresizable native groups must fit the new band.
Captions share a fixed baseline. See [API](API.md).

## Project license

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**, matching
FLTK's LGPL version 2 plus its exception. See [LICENSE](LICENSE) for the full
grant and [licensing scope](docs/LICENSING.md) for third-party boundaries.

fltk-ribbon is based in part on the work of the
[FLTK project](https://www.fltk.org/).

Version 0.4.1 respects disabled split menus for Alt+Down, while an enabled menu can
remain usable beside a disabled primary action. Source and installed-consumer
native contracts cover both cases; no public value layout changes.
