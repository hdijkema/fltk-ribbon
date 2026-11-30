# Build and package boundary

Builds C++17 static fltk-ribbon and alias fltk-ribbon::fltk-ribbon against an
explicit installed FLTK 1.4.5 (or an existing fltk::fltk target). No downloads,
engine/editor, CSS, toolbar, image decoder or host database is required.

Tests and the standalone example default on only for a top-level build. Native
contracts require a display and a bounded 30-second CTest. Public include paths,
static archive, namespaced export, package config/version and existing LGPL license
install through standard CMake facilities. MSVC source uses UTF-8 and /W4.

tests/consumer configures independently through find_package; it does not include
the source build as a subdirectory. Windows/MSVC Release source and installed
contracts have passed. Other platforms/distribution toolchains remain unqualified.

## Foundation sources

The same static target now compiles ribbon.cpp (Group/Ribbon), page.cpp (responsive
Page/panel) and controls.cpp (Column/SplitButton/Gallery). All public types remain
in the installed ribbon.h and require no new link dependency. The independent
consumer compiles the expanded contracts against the installed archive/header.
