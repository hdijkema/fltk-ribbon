# Native column, split action and gallery composition

Column is a nonresizable Fl_Group with one, two or three rows in a 76-pixel band.
add_control validates row span/capacity and ancestor cycles before parenting, then
uses a two-pixel gap and updates FLTK's initial geometry. Group owns its columns;
columns own controls. One three-row span is a large control; two-row columns give
two 37-pixel controls. No command or widget value is copied.

SplitButton retains an externally created heap Fl_Button as the main action and
adds Fl_Menu_Button for its separate menu. resize puts a large action above a
20-pixel arrow or a small action beside it. Main/arrow callbacks remain separate.
Alt+Down opens the native menu; Space on its arrow uses native FLTK handling.
Cancellation, submenu grabs, labels and item callbacks follow Fl_Menu_Button. The
host supplies menu translations, image ownership, enablement and action state.

Gallery is a horizontal Fl_Scroll of host-owned preview buttons transferred into
FLTK ownership. It retains item widths, reserves native scrollbar height, clamps
stale offsets after widening and reveals focused items after native events. Preview
fonts, captions, selected values and exclusive selection are host policy. Direct
programmatic focus may need a subsequent handle/layout/reveal interaction.

Everything runs on the GUI thread. No SVG decoder, CSS, engine, threads or storage
is required. Source and installed contracts exercise actual callbacks, menu Escape,
column capacity, gallery overflow and retained values. This is not a virtualized
font list, a document-style model or an accessibility/key-tip implementation.
