// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/fl_ask.H>

// The reusable component knows no document commands; this host supplies actions.
int main() {
    Fl_Double_Window window(850, 320, "Native FLTK ribbon");
    auto* ribbon = new fltk_ribbon::Ribbon(0, 0, 850);
    auto& home = ribbon->add_page("&Home");
    auto& clipboard = home.add_group("Clipboard", 180);
    auto* paste = new Fl_Button(0, 0, 1, 1, "Paste");
    paste->callback([](Fl_Widget*, void*) { fl_message("Host action invoked"); });
    clipboard.add_control(*paste, 0, 0, 70, 72);
    auto& font = home.add_group("Font", 170);
    auto* bold = new Fl_Button(0, 0, 1, 1, "Bold"); bold->type(FL_TOGGLE_BUTTON);
    font.add_control(*bold, 0, 0, 70, 30);
    ribbon->add_page("&Insert").add_group("Objects", 180);
    auto* collapse = new Fl_Button(15, 220, 170, 30, "Collapse / expand");
    collapse->callback([](Fl_Widget*, void* p) {
        auto& ribbon = *static_cast<fltk_ribbon::Ribbon*>(p); ribbon.collapsed(!ribbon.collapsed());
    }, ribbon);
    window.end(); window.size_range(300, 260); window.show();
    return Fl::run();
}
