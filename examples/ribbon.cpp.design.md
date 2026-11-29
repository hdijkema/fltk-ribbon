# Standalone host example

Constructs Home/Insert pages, labeled groups, a large Paste control, a native Bold
toggle and an external collapse/expand button. The host owns the example action
(a message dialog); the ribbon owns presentation only. Ordinary FLTK parent
destruction releases controls. It requires a display and touches no preferences,
documents, clipboard or storage. The example is independent of Typelior and CSS.
