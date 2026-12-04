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

## Preview gallery version boundary

The target adds gallery_item.cpp (flat native preview tiles) and gallery_popup.cpp
(grid/lifetime/scoped outside dismissal). Gallery now derives from Fl_Group and
lends its internal scroll explicitly. Version 0.2.0 records this necessary public
base/layout change; installed consumers request 0.2 and are rebuilt. No required
dependency, C++ standard, download, license or document API change is introduced.

Version 0.2.1 adds DialogLauncher to the installed public header/static archive
and reduces section-caption typography. Rebuild consumers; FLTK is still the only
required library. Independent consumers require 0.2.1 to prove the new symbol.

## Compact layout profile, 0.3

Version 0.3.0 marks the smaller content-band contract. Manual source clients may
need shorter controls; source and installed consumers rebuild together.

Current dropdown-composition update requires 0.3.1. Source and installed
consumers retain native FLTK controls and independently verify the updated package.

Version 0.3.2 supplied the revised caption and specialized menu dispatch.
Source and installed contract targets qualify native fallback and subtype dispatch.

## Context actions and list membership, 0.4 (2026-12-02)

SDK 0.4.0 records the new context/list-row/membership APIs and changed private native class layouts. Rebuild static consumers; toolkit dependency/export policy stays unchanged.

## Independent action/menu state (2026-12-04)

Patch version 0.4.1 carries the disabled split-menu keyboard guard. Public class layouts/signatures, dependencies and SameMinorVersion compatibility remain unchanged.
