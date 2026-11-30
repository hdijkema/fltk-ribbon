# ADR-002: Native ribbon composition and responsive groups

Status: accepted and implemented. Date: 2026-11-30.

## Problem

The initial ribbon grouped manually positioned rectangular buttons. A reusable
foundation needs measured large/small controls, menus, previews and access to the
same controls when a window becomes narrower, without duplicating command state.

## Make or Reuse Open Source

Reuse FLTK Fl_Group parenting, Fl_Button, Fl_Menu_Button and Fl_Scroll, and preserve
host callbacks. Inspected local FLTK 1.4.5 Fl_Menu_Button.cxx and Fl.cxx: native menus
provide cancellation, keyboard selection and grabs; normal modal windows block
outside clicks. Reuse these contracts rather than replace global event dispatch.

Inspected neighboring fltk-toolbar/include/fltk_toolbar_svg.h and its source:
SvgButton already owns DPI-aware active/disabled images and refreshes selected/
theme backgrounds. Typelior reuses it through existing Fl_Css_Widget; ribbon itself
keeps only FLTK as a dependency. No extra SVG engine or GUI framework is needed.

Inspected fltk-cell/include/fltk_cell.h and README: its drawers/editors operate on
caller-provided data-table cell rectangles, values and styles. It does not perform
widget layout, own ribbon controls or provide command menus. Adding it would not
replace the missing layout/interaction. Keep it out of this component; assess it
again for actual data-table/property-grid requirements.

No existing neighboring component supplies multi-row groups, split composition or
responsive native-control panels. Implement these small specific compositions in
the already authorized fltk-ribbon repository. No fork or commercial component.

## Decision

Column owns up to three rows in the 76-pixel content band. Group derives expanded
widths from columns and can expose a native caption launcher. SplitButton retains
the actual host action button and a separate native menu arrow. Gallery arranges
native preview buttons. Hosts retain semantics, values, translations and images.

Groups opt into priority-based compaction. A compact trigger opens the same group
in a screen-bounded modal panel, restores ownership on exit and preserves values/
callbacks. Close/Escape dismiss only presentation. Immediate actions remain canonical
host edits/undo; the panel is not a second property draft. Below the compact minimum,
native scrolling remains available. Existing manual groups remain compatible.

A modal panel is a deliberate bounded first implementation: it supports nested
native choices/menus/dialogs without dispatch hooks but does not yet dismiss by
outside click. Modeless dismissal/key tips/accessibility and richer preview galleries
remain subsequent work. Callback destruction/reparenting of managed objects during
an open panel is unsupported and documented.

## Verification

Source and independently installed native contracts exercise two/three-row geometry,
validation/ownership, separate main/menu callbacks, actual native menu cancellation,
gallery overflow, collapse priority, panel action/Escape, expansion and exactly-once
destruction. Typelior tests real font changes from the compact panel, undo, shared
commands, translation, recovery and unchanged canonical PDF output. Visual review
covers actual wide/narrow/light/dark/panel output. No user recovery, clipboard,
patient data, external office process or normal-build network access is required.
