// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace fltk_ribbon;
namespace {
void require(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
template<class Action> void rejects(Action action) {
    bool failed = false; try { action(); } catch (const std::invalid_argument&) { failed = true; }
    require(failed, "Invalid ribbon operation was accepted");
}
struct LifetimeButton : Fl_Button {
    int& deaths;
    explicit LifetimeButton(int& count) : Fl_Button(0, 0, 1, 1), deaths(count) {}
    ~LifetimeButton() override { ++deaths; }
};
// Exercise FLTK's own tab keyboard path, restoring event globals afterward.
void right(Fl_Tabs& tabs) {
    const auto old_key = Fl::e_keysym, old_state = Fl::e_state;
    Fl::e_keysym = FL_Right; Fl::e_state = 0;
    const auto result = tabs.handle(FL_KEYDOWN);
    Fl::e_keysym = old_key; Fl::e_state = old_state;
    require(result == 1, "Native tabs did not handle Right");
}
}

// Native construction, overflow, context ownership and focus require a display.
// There is no clipboard, document, preference, engine or recovery access here.
int main() {
    try {
        int deaths = 0;
        {
            Fl_Double_Window window(700, 260, "Ribbon contracts");
            auto* ribbon = new Ribbon(0, 0, 700);
            require(Fl_Group::current() == &window, "Ribbon constructor leaked its current group");
            auto& home = ribbon->add_page(std::string("&Home").c_str());
            auto& insert = ribbon->add_page("&Insert");
            auto& context = ribbon->add_page("&Table tools");
            Page* last_page = nullptr;
            for (int i = 0; i < 8; ++i) last_page = &ribbon->add_page(("Extra page " + std::to_string(i)).c_str());
            int changes = 0;
            ribbon->callback([](Fl_Widget*, void* p) { ++*static_cast<int*>(p); }, &changes);
            auto& group = home.add_group(std::string("Clipboard").c_str(), 170);
            auto* action = new LifetimeButton(deaths);
            action->copy_label("Paste");
            int clicks = 0;
            action->callback([](Fl_Widget*, void* p) { ++*static_cast<int*>(p); }, &clicks);
            group.add_control(*action, 0, 0, 65, 72);
            action->do_callback(); require(clicks == 1, "Reparenting lost native callback/context");
            action->type(FL_TOGGLE_BUTTON); action->value(1); action->deactivate();
            require(action->value() == 1 && !action->active(), "Native state was not retained"); action->activate();
            for (int i = 0; i < 5; ++i) home.add_group("More controls", 170);
            auto& far_group = home.add_group("Last group", 120);
            auto* far = new Fl_Button(0, 0, 1, 1, "Last action");
            far_group.add_control(*far, 0, 0, 100, 28);
            require(std::string(home.label()) == "&Home" && std::string(group.label()) == "Clipboard", "Temporary labels were not copied");
            rejects([&] { group.add_control(*action, -1, 0, 20, 20); });
            rejects([&] { group.add_control(group, 0, 0, 20, 20); });
            require(action->parent() == &group, "Rejected placement changed ownership");
            window.end(); window.show(); Fl::check();
            require(ribbon->selected() == &home, "Initial page is wrong");
            Fl::focus(&ribbon->tabs()); right(ribbon->tabs());
            require(ribbon->selected() == &insert && changes > 0, "Native keyboard page selection/callback failed");
            for (int i = 0; i < 9; ++i) right(ribbon->tabs());
            require(ribbon->selected() == last_page, "Native keyboard cannot reach an overflowing tab");
            ribbon->select(context); ribbon->available(context, false);
            require(ribbon->selected() != &context && context.parent() == ribbon && !context.visible() && !ribbon->available(context),
                "Context hiding left a selectable tab or lost its owner");
            rejects([&] { ribbon->select(context); });
            ribbon->available(context, true);
            require(context.parent() == &ribbon->tabs() && ribbon->tabs().child(2) == &context, "Context reactivation lost tab order");
            ribbon->select(home); ribbon->resize(10, 10, 300, 166); Fl::check();
            home.reveal(*far); Fl::check();
            require(home.scroll().xposition() > 0 && far->x() >= home.scroll().x() &&
                far->x() + far->w() <= home.scroll().x() + home.scroll().w(), "Overflow action cannot be revealed");
            ribbon->resize(0, 0, 1600, 166); Fl::check();
            if (home.scroll().xposition() != 0) throw std::runtime_error("Wide resize retained offset=" + std::to_string(home.scroll().xposition()) +
                " scroll-width=" + std::to_string(home.scroll().w()) + " first-group-width=" + std::to_string(group.w()));
            Fl::focus(action); ribbon->collapsed(true);
            require(ribbon->h() == 30 && !home.scroll().visible() && Fl::focus() == &ribbon->tabs(),
                "Collapsed ribbon retained content or hidden keyboard focus");
            right(ribbon->tabs());
            require(ribbon->h() == 166 && home.scroll().visible() && action->value() == 1,
                "Native tab selection did not expand or retain control state");
            ribbon->available(context, false); // Hidden pages must also be destroyed.
            window.hide();
        }
        require(deaths == 1, "Transferred controls were leaked or destroyed twice");
        std::cout << "PASS native ribbon parenting, callbacks, keyboard tabs, contextual pages, overflow and collapse\n";
        return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
