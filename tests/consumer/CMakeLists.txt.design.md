# Installed native consumer

A standalone project requests find_package(fltk-ribbon 0.1 CONFIG REQUIRED), links
only the exported target and compiles the same public-API/native contracts. This
detects missing installed headers, target visibility and transitive FLTK linkage.
It requires explicit FLTK/ribbon prefixes and a display, with a bounded timeout.
It does not compile ribbon implementation sources or consume another editor.

## Version 0.2

find_package requests 0.2 for the composed Gallery API, rejecting an old 0.1 SDK.
The same expanded native contracts link solely against installed headers/archive.
They now exercise preview items, expanded-grid cancellation/activation and dispatch
restoration, including a grid inside a compact panel.

The installed consumer now requires 0.2.1 and instantiates DialogLauncher through
the exported SDK. The shared contract checks parenting and callback execution.

## Compact layout profile, 0.3

Require 0.3.0 to qualify compact row geometry, captions and popup restoration
against matching installed headers/archive.

Current dropdown-composition update requires 0.3.1. Source and installed
consumers retain native FLTK controls and independently verify the updated package.

The consumer now requires 0.3.2 so specialized Alt+Down dispatch and caption policy
are consistent with source builds. The same actual native contract source is linked.

## Context actions and list membership, 0.4 (2026-12-02)

Require installed 0.4.0 and compile the same contracts against exported public headers/targets, including context/membership APIs.

## Independent action/menu state (2026-12-04)

Require installed component 0.4.1; compile/run the same contract fixture against the exported archive and public headers, not source targets.
