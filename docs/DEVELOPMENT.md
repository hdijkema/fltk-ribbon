# Structure and interaction

| File | Responsibility | Design |
| --- | --- | --- |
| [ribbon.h](../include/fltk_ribbon/ribbon.h) | Group/Page/Ribbon API and ownership | [design](../include/fltk_ribbon/ribbon.h.design.md) |
| [ribbon.cpp](../src/ribbon.cpp) | Group columns, ribbon tabs/context/focus | [design](../src/ribbon.cpp.design.md) |
| [page.cpp](../src/page.cpp) | Responsive groups and retained-control panels | [design](../src/page.cpp.design.md) |
| [controls.cpp](../src/controls.cpp) | Native columns, split actions and gallery | [design](../src/controls.cpp.design.md) |
| [CMakeLists.txt](../CMakeLists.txt) | Static library and package exports | [design](../CMakeLists.txt.design.md) |
| [Package config](../cmake/fltk-ribbon-config.cmake.in) | Independent installed discovery | [design](../cmake/fltk-ribbon-config.cmake.in.design.md) |
| [Example](../examples/ribbon.cpp) | Ordinary standalone action host | [design](../examples/ribbon.cpp.design.md) |
| [Contracts](../tests/contracts.cpp) | Native interaction and lifetimes | [design](../tests/contracts.cpp.design.md) |
| [Installed consumer](../tests/consumer/CMakeLists.txt) | Export/header/runtime qualification | [design](../tests/consumer/CMakeLists.txt.design.md) |

Native tab interaction selects a Page and reports through Ribbon's callback. A
control click retains its own FLTK callback/context and goes straight to its host
action. Context changes call available(), which retains ownership while removing
the tab from native enumeration. The host may change document state independently;
the ribbon does not subscribe to an engine or generate history entries.

Build with an explicit FLTK_DIR. Example qualified Windows paths:

```powershell
cmake -S . -B build/Release -G "Visual Studio 17 2022" -A x64 `
  -DFLTK_DIR=C:/devel/zc5/FLTK/fltk-css/build/install-release/CMake `
  -DCMAKE_INSTALL_PREFIX=C:/devel/zc5/FLTK/fltk-ribbon/build/install
cmake --build build/Release --config Release
ctest --test-dir build/Release -C Release --output-on-failure
cmake --install build/Release --config Release
cmake -S tests/consumer -B build/consumer -G "Visual Studio 17 2022" -A x64 `
  -Dfltk-ribbon_DIR=C:/devel/zc5/FLTK/fltk-ribbon/build/install/lib/cmake/fltk-ribbon `
  -DFLTK_DIR=C:/devel/zc5/FLTK/fltk-css/build/install-release/CMake
cmake --build build/consumer --config Release
ctest --test-dir build/consumer -C Release --output-on-failure
```

Source and installed native contracts pass 1/1 each on Windows/MSVC Release.
Typelior separately qualifies actual command mapping, context transitions,
light/dark chrome, translation, collapsed workspace and synthetic recovery.
Mandatory tests use no system clipboard/user data. Other platforms, screen-reader
behavior, custom key tips and complete Office-equivalent controls remain open.

## Foundation interaction flow

```mermaid
flowchart LR
    Resize[Window resize] --> Layout[Page layout and collapse priorities]
    Layout --> Trigger[Compact group trigger]
    Trigger --> Panel[Same controls in bounded panel]
    Panel --> Callback[Original native callback]
    Callback --> Host[Host command and history]
    Panel --> Restore[Close / Escape restores owner and focus]
```

The source and independently installed consumer each pass 1/1 expanded contracts.
Typelior source and installed suites each pass 13/13; actual light/dark/narrow and
font-panel captures plus the production PDF were inspected. Tests use synthetic
isolated state. See [ADR-002](adr/002-ribbon-foundation.md) for component selection
and the deliberate first modal-panel limit. The host supplies SVG/CSS; fltk-cell's
data-cell drawers/editors do not replace ribbon widget composition.

## Flat preview gallery, version 0.2

[gallery_item.cpp](../src/gallery_item.cpp) and
[design](../src/gallery_item.cpp.design.md) own flat sample/caption painting and
native activation. [gallery_popup.cpp](../src/gallery_popup.cpp) and
[design](../src/gallery_popup.cpp.design.md) own grid geometry, same-item lifetime,
keyboard navigation and scoped outside cancellation. [ADR-003](adr/003-preview-gallery.md)
records reuse and the necessary 0.2 API/base change. Gallery composes its viewport;
static consumers rebuild and request 0.2. The source and independently installed
contracts qualify the grid, including dispatch restoration and nested compact
panels. The older group panels retain their distinct Close/Escape behavior.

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

## Dialog launchers and section typography, 0.2.1

[controls.cpp](../src/controls.cpp.design.md) owns the new public DialogLauncher;
[ribbon.cpp](../src/ribbon.cpp.design.md) derives smaller section captions from
host label size. Group ownership/layout and callbacks remain unchanged. The host
wraps the native button with optional CSS and supplies the actual settings action.
[ADR-004](adr/004-dialog-launcher-and-caption-hierarchy.md) records reuse and bounds.
Windows/MSVC Release native and installed consumers pass 1/1 each. Typelior source/
installed suites pass 17/17 each; actual light/dark captures verify marks/captions.

## Compact content, 0.3

Column, Group, compact panels and expanded Ribbon share a smaller profile. Hosts
update manual tools and inner nonresizable groups. Source/installed contracts check
geometry, overflow and popup restoration; Typelior light/dark/narrow captures check
adoption. See [ADR-005](adr/005-compact-content-band.md).

Native split-menu styling is supplied by the host through the two-control
constructor. Do not clone menu items/callbacks or add a CSS dependency here.
Group draws its caption once inside the fixed caption band; parent outside-label
painting must stay disabled. Existing compact/overflow ownership remains unchanged.

Caption refinement 0.3.2 uses a 90% size and explicit bottom-stroke baseline. Avoid
changing document/editor geometry for this caption-only adjustment. Alt+Down tests
also cover a specialized menu handler, preserving native fallback for regular menus.

## Gallery context and membership, 0.4

GalleryItem::context_menu accepts std::function<bool(GalleryItem&)>; right-click,
Menu and Shift+F10 call it without primary activation. Return true after choosing
an action to dismiss the expanded grid. Queue structural mutations until popup
return. list_row(true) draws a flat caption or borrowed native image; the host must
keep that image alive. Gallery::visible(item,bool) retains objects/callbacks while
changing strip/grid membership; unknown items throw, hidden reveal is silent.
Membership changes close an active grid safely. Rebuild native static consumers.
See [ADR-006](adr/006-context-and-membership.md).

Version 0.4.1 checks menu active state before SplitButton Alt+Down dispatch. Native source and installed-consumer contracts cover disabled menus and independently disabled primary actions; no application command policy is introduced.
