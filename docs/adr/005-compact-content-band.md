# ADR-005: Compact ribbon content band

Date: 2026-12-01. Status: implemented in 0.3.0.

Reuse native FLTK composition and existing ribbon measurement/overflow. The former
76-pixel content/108-pixel group made fields/whitespace too tall. Reduce content/
group/expanded heights to 64/88/130 logical pixels, retaining the 30-pixel header/
collapse and actual scrollbar clearance. Two rows give 31 at 33 pitch; three 20
at 22 pitch. All captions/launchers keep the same group-relative baseline.

This Make or Reuse Open Source choice adds no library, fork or layout framework.
Native callbacks/parenting remain. Version 0.3 requires manual controls to fit 64;
host-owned nonresizable subgroup children also need resizing. Normal/compact panels
share the profile. Native source/installed contracts check geometry, ownership,
keyboard, overflow and restoration; actual Typelior captures check adoption.
