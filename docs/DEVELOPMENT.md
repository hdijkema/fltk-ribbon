# Structure and interaction

| File | Responsibility | Design |
| --- | --- | --- |
| [ribbon.h](../include/fltk_ribbon/ribbon.h) | Group/Page/Ribbon API and ownership | [design](../include/fltk_ribbon/ribbon.h.design.md) |
| [ribbon.cpp](../src/ribbon.cpp) | Native layout, context, focus and overflow | [design](../src/ribbon.cpp.design.md) |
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
