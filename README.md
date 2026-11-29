# fltk-ribbon
A ribbon implementation for FLTK.

Reusable native ribbon for Typelior and other FLTK applications. The first native
Group/Page/Ribbon implementation, static CMake package, standalone example and
source/installed interaction contracts are implemented.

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
Key-tip overlays, screen-reader qualification and complete Office controls remain
later work. Windows/MSVC Release source and installed contracts pass 1/1 each.
