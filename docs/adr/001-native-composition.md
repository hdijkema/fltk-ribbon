# ADR-001: Compose the first ribbon from native FLTK controls

Status: accepted and implemented. Date: 2026-11-29.

## Make or Reuse Open Source

Reuse FLTK 1.4.5 Fl_Tabs for tab selection, mnemonics, keyboard handling and overflow
pulldown; Fl_Scroll for horizontally overflowing groups; ordinary controls for
actions and values. Source inspection of the installed headers confirmed native
tab overflow modes, parenting, clipping and focus contracts. The neighboring
fltk-toolbar source provides independently usable SvgButton with owned DPI-aware
images; Typelior reuses it without making it a ribbon dependency.

The toolbar's one-row layout does not provide pages or captioned multi-row groups.
Add a compact Group/Page/Ribbon composition layer and caption/separator drawing.
Do not add a second GUI toolkit, browser, document dependency, command framework
or commercial component. CSS remains an optional host adapter through standard
properties. No existing open-source engine needs to be forked for this UI slice.

## Decision and consequences

Use measured group widths and a simple content band for native controls. Overflow
scrolls instead of dropping commands. Contextual pages move outside tab enumeration
but remain owned and stable. Collapse hides controls and restores header focus;
host callbacks adjust workspace geometry. Labels are copied by factories.

This gives a small standalone C++17 static package, buildable offline against an
explicit SDK, with no dependency on Typelior/Turjan. Existing repository LGPL terms
remain unchanged. Tests cover native callbacks, focus, overflow, collapse, context
ownership/destruction and an independently installed consumer. No Office visual
parity, screen-reader qualification, key-tip overlay or cross-platform validation
is claimed. Those remain explicit later requirements.
