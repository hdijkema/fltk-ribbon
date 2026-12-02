# ADR-006: Gallery context hooks and session membership

Date: 2026-12-02. Status: implemented in 0.4.0.

Make or Reuse Open Source: extend the existing native GalleryItem/Gallery instead
of copying a style-specific gallery into a host. context_menu handles right-click,
Menu and Shift+F10 independently of primary activation, including mouse release.
A true return dismisses the expanded grid. Host actions own menu policy and queue
structural edits after return; Fl_Widget_Tracker guards callback deletion.

list_row reuses copied captions and borrowed Fl_Widget images for flat native
lists. visible(item,bool) retains membership/object lifetime independently of the
current strip or popup parent. Changing membership safely closes/restores a grid.
No document/style registry, persistence, font renderer, docking or CSS dependency
enters this component. New private fields require rebuilt static consumers.
