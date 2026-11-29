# Installed native consumer

A standalone project requests find_package(fltk-ribbon 0.1 CONFIG REQUIRED), links
only the exported target and compiles the same public-API/native contracts. This
detects missing installed headers, target visibility and transitive FLTK linkage.
It requires explicit FLTK/ribbon prefixes and a display, with a bounded timeout.
It does not compile ribbon implementation sources or consume another editor.
