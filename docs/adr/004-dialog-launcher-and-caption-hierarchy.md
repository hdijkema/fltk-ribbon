# ADR-004: Consistent settings launchers and section hierarchy

Date: 2026-12-01. Status: implemented in 0.2.1.

## Problem and Make or Reuse Open Source decision

Hosts used a Unicode diagonal arrow and an ellipsis for the same caption-corner
settings action. Those labels have different meanings and font-dependent shapes.
Reuse FLTK Fl_Button for input, callbacks, box, focus, colors and ownership. Extend
it with one small line-drawn corner/diagonal mark as public DialogLauncher. No new
framework/icon library, font dependency, fork or renderer is necessary. A tiny
purposeful drawing is simpler to maintain than another dependency for one mark.
The existing optional CSS host wrapper supplies its normal hover/active box.

## Contract and consequences

The optional constructor label is copied as a tooltip. The host supplies the real
action, translation and dialog; Group::launcher retains its existing button API
and ownership. A native flat box gets a palette-derived highlight. Custom boxes
keep their native/CSS painting. Inactive mark/focus use FLTK properties. The
library still depends only on FLTK and remains LGPL-2.0-only WITH FLTK-exception.

Group section text becomes about 80% of its former derived size with an 8-pixel
minimum. Host label size remains authoritative. Other text and geometry remain
unchanged. This is a visual hierarchy improvement, not an Office appearance claim.

Windows/MSVC Release native and independently installed consumers pass 1/1 each,
including public symbol linkage, ownership and callback. Typelior source/installed
17/17 suites and synthetic light/dark captures qualify adoption. Other platform,
accessibility and wider DPI coverage remain open. No document/format changes.
