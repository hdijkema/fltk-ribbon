# Native ribbon API

`Ribbon`, `Page` and `Group` compose ordinary FLTK widgets on the GUI thread.
The host supplies actions, translation, icons, tooltips, state and theme values.
There is no document/editor/SQLite dependency or independent command framework.

Ribbon owns native Fl_Tabs plus unavailable contextual pages. add_page copies the
caption and returns a borrowed stable page reference. select requires an available
owned page and does not invoke a synthetic callback. available reparents contextual
pages outside native tab enumeration while keeping ownership and controls. Foreign
pages reject. The host must not manually delete/reparent managed pages/groups or
call inherited clear(); tabs() is borrowed for native focus/interaction only.

The ordinary callback reports native page interaction, availability and collapsed
state changes. It runs synchronously on the GUI thread; the host may resize its
workspace using preferred_height(), currently 166 expanded or 30 collapsed.
Collapse hides scroll content and moves focus out of it. Selecting a native tab
expands a collapsed ribbon. Ordinary property setters cause no document changes.

Page adds fixed-width groups and uses native horizontal scrolling for overflow.
reveal scrolls a descendant into view without moving focus; invalid descendants
reject. Ribbon's handled keyboard events reveal the focused control. Native tab
overflow uses FLTK's pulldown, so tabs are not simply clipped out of reach.

Group transfers heap controls through add_control. Native callbacks, labels,
shortcuts, toggle/value states and tooltips survive. Positions are relative to its
content band (width-12 by 76), with padding excluded. Validation precedes ownership
transfer. A group has a 108-pixel height including its caption/separator. Ordinary
native controls support large buttons or multiple short rows without a control
factory or a new widget hierarchy for each command.

Labels created by library factories are copied. The host owns any subsequent label,
tooltip/image lifetimes according to normal FLTK contracts. Appearance uses native
color/selection_color/label properties; CSS is optional and not a dependency.
Windows native and installed-consumer contracts are qualified. Key-tip overlays,
custom accessibility adapters, dynamic removal and Office-complete controls are
not implemented. No Linux/macOS qualification or long-menu performance claim.
