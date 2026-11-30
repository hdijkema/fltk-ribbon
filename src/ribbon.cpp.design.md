# Group and ribbon ownership/layout

Group owns native controls or automatically measured Column children. Manual
add_control validates its 76-pixel content rectangle before reparenting. add_column
rejects mixing manual and automatic placement, validates width/row count and grows
the expanded group width from its actual columns. FLTK group movement translates
the children; a final Ribbon::layout places groups after construction. An optional
native launcher sits beside the caption and retains its host callback. draw adds
only caption/separator; controls perform their own native drawing.

Ribbon wraps Fl_Tabs with native overflow pulldown and callbacks. Page objects are
stable. available transfers contextual pages between the tabs and hidden outer
owner, restoring the original available-page order. Focus inside a hidden context
moves to the header. Other editor focus is untouched. select does not synthesize
an action callback. The implementation of Page is in page.cpp; reusable controls
are in controls.cpp, keeping their lifetime and interaction boundaries visible.

collapsed captures child focus before hiding content, sets preferred height to
30/166 and reports the change to the host. Native tab interaction re-expands the
ribbon. layout retains the 30-pixel header and pane selection background. handle
lets native FLTK dispatch first, then reveals focused page controls. Translation
and theme changes are host property updates followed by layout, not document edits.
All operations and callbacks run on the GUI thread. No worker, storage, CSS, SVG
or document dependency exists in the library. Native/installed contracts cover
parenting, callbacks, keyboard tabs, context order, focus, overflow and collapse.
