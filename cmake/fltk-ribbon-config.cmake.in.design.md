# Installed discovery

The generated config initializes package paths, finds FLTK 1.4.5 CONFIG and loads
the exported fltk-ribbon::fltk-ribbon target. Static consumers receive its FLTK
link requirement. No source-tree path, download or unrelated library discovery.
The independent consumer build verifies header/target discovery and native behavior.
