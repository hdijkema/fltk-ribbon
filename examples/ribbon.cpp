// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <FL/fl_ask.H>

// The component owns presentation only. This standalone host supplies its actions.
int main() {
    Fl_Double_Window window(850, 320, "Native FLTK ribbon");
    auto* ribbon = new fltk_ribbon::Ribbon(0, 0, 850);
    auto& home = ribbon->add_page("&Home");
    auto& clipboard = home.add_group("Clipboard");
    clipboard.collapse_priority(0);
    auto& primary = clipboard.add_column(72);
    auto* paste = new Fl_Button(0, 0, 1, 1, "Paste");
    paste->callback([](Fl_Widget*, void*) { fl_message("Host action invoked"); });
    auto* split = new fltk_ribbon::SplitButton(*paste);
    split->menu().add("Paste plain text", 0, [](Fl_Widget*, void*) { fl_message("Host alternative invoked"); });
    primary.add_control(*split, 3);
    auto& secondary = clipboard.add_column(76);
    secondary.add_control(*new Fl_Button(0, 0, 1, 1, "Cut"));
    secondary.add_control(*new Fl_Button(0, 0, 1, 1, "Copy"));
    auto& font = home.add_group("Font");
    font.collapse_priority(10);
    auto& font_column = font.add_column(144, 2);
    auto* choice = new Fl_Choice(0, 0, 1, 1);
    choice->add("Example family 1|Example family 2"); choice->value(0);
    font_column.add_control(*choice);
    auto* bold = new Fl_Button(0, 0, 1, 1, "Bold");
    bold->type(FL_TOGGLE_BUTTON);
    font_column.add_control(*bold);
    auto& styles = home.add_group("Styles");
    styles.collapse_priority(20);
    auto& style_column = styles.add_column(300);
    auto* gallery = new fltk_ribbon::Gallery(0, 0, 300, 76);
    style_column.add_control(*gallery, 3);
    for (auto* caption : {"Normal", "Heading 1", "Heading 2", "Title"}) {
        auto* item = new fltk_ribbon::GalleryItem(0, 0, 1, 1, caption);
        item->preview("AaBbCc", FL_HELVETICA, 18);
        gallery->add_item(*item, 90);
    }
    ribbon->add_page("&Insert").add_group("Objects", 180);
    auto* collapse = new Fl_Button(15, 220, 170, 30, "Collapse / expand");
    collapse->callback([](Fl_Widget*, void* p) {
        auto& ribbon = *static_cast<fltk_ribbon::Ribbon*>(p);
        ribbon.collapsed(!ribbon.collapsed());
        ribbon.window()->init_sizes();
    }, ribbon);
    window.end(); window.size_range(300, 320, 0, 320); window.resizable(ribbon);
    ribbon->layout(); window.show();
    return Fl::run();
}
