// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Choice.H>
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
// Model a specialized native-menu subtype without constructing a document host.
struct SpecializedMenu : Fl_Menu_Button {
    int calls = 0;
    SpecializedMenu() : Fl_Menu_Button(0,0,20,28) {}
    int handle(int event) override {
        if (event == FL_KEYDOWN && Fl::event_key() == FL_Down && Fl::event_state(FL_ALT)) { ++calls; return 1; }
        return Fl_Menu_Button::handle(event);
    }
};
// Exercise FLTK's own tab keyboard path, restoring event globals afterward.
void right(Fl_Tabs& tabs) {
    const auto old_key = Fl::e_keysym, old_state = Fl::e_state;
    Fl::e_keysym = FL_Right; Fl::e_state = 0;
    const auto result = tabs.handle(FL_KEYDOWN);
    Fl::e_keysym = old_key; Fl::e_state = old_state;
    require(result == 1, "Native tabs did not handle Right");
}

// Dismiss the real native menu without a physical keyboard or system clipboard.
void dismiss_menu(void* context) {
    auto* grab = Fl::grab();
    if (!grab) return;
    *static_cast<bool*>(context) = true;
    const int old = Fl::e_keysym;
    Fl::e_keysym = FL_Escape;
    Fl::handle(FL_KEYDOWN, grab);
    Fl::e_keysym = old;
}

struct PanelProbe { Group* group; Fl_Button* action; bool observed = false; };
void inspect_panel(void* context) {
    auto& probe = *static_cast<PanelProbe*>(context);
    auto* panel = Fl::modal();
    if (!panel) return;
    probe.observed = panel->contains(probe.group) && probe.group->contains(probe.action) && probe.action->active_r();
    probe.action->do_callback();
    panel->do_callback();
}

void escape_panel(void* context) {
    auto* panel = Fl::modal();
    if (!panel) return;
    *static_cast<bool*>(context) = true;
    const int old = Fl::e_keysym;
    Fl::e_keysym = FL_Escape;
    Fl::handle(FL_SHORTCUT, panel);
    Fl::e_keysym = old;
}

Fl_Event_Dispatch delegated = nullptr;
int forwarded = 0;
int host_dispatch(int event, Fl_Window* window) {
    ++forwarded;
    return delegated ? delegated(event, window) : Fl::handle_(event, window);
}
struct GalleryProbe { Fl_Window* host; Fl_Button* item; int mode; bool observed = false; };
// Exercise real popup ownership, focus-only navigation, cancellation and activation.
void inspect_gallery(void* context) {
    auto& probe = *static_cast<GalleryProbe*>(context);
    auto* panel = Fl::modal();
    if (!panel) return;
    probe.observed = panel->contains(probe.item);
    const int key = Fl::e_keysym, state = Fl::e_state;
    Fl::e_state = 0;
    if (probe.mode == 2) {
        probe.item->take_focus(); Fl::e_keysym = FL_Enter;
        probe.item->handle(FL_KEYDOWN);
    } else if (probe.mode == 1) {
        const int x = Fl::e_x_root, y = Fl::e_y_root;
        Fl::e_x_root = panel->x_root() - 4; Fl::e_y_root = panel->y_root();
        Fl::handle(FL_PUSH, probe.host);
        Fl::e_x_root = x; Fl::e_y_root = y;
    } else if (probe.mode == 3) {
        const int x = Fl::e_x, y = Fl::e_y;
        Fl::e_x = probe.item->x() + 2; Fl::e_y = probe.item->y() + 2;
        probe.item->handle(FL_PUSH);
        bool escaped = false; escape_panel(&escaped);
        Fl::e_x = x; Fl::e_y = y;
        probe.observed = probe.observed && escaped && !probe.item->value();
    } else {
        auto* first_focus = Fl::focus();
        Fl::e_keysym = FL_Down; Fl::handle(FL_KEYDOWN, panel);
        probe.observed = probe.observed && Fl::focus() != first_focus;
        bool escaped = false; escape_panel(&escaped);
        probe.observed = probe.observed && escaped;
    }
    Fl::e_keysym = key; Fl::e_state = state;
}

struct NestedProbe { Gallery* gallery; Fl_Button* item; Fl_Window* host; bool observed = false; };
struct ContextProbe { GalleryItem* item; bool handled = false; };
// Invoke a real tile menu hook inside the expanded gallery without applying it.
void context_in_gallery(void* context) {
    auto& probe = *static_cast<ContextProbe*>(context);
    const int old_key = Fl::e_keysym;
    Fl::e_keysym = FL_Menu;
    probe.handled = probe.item->handle(FL_KEYDOWN) == 1;
    Fl::e_keysym = old_key;
}
// A compact group can contain a gallery; dismissing its grid must retain the panel.
void inspect_nested_gallery(void* context) {
    auto& probe = *static_cast<NestedProbe*>(context);
    auto* outer = Fl::modal();
    if (!outer) return;
    GalleryProbe inner{probe.host, probe.item, 1};
    Fl::add_timeout(.02, inspect_gallery, &inner);
    probe.gallery->popup(3);
    Fl::remove_timeout(inspect_gallery, &inner);
    probe.observed = inner.observed && Fl::modal() == outer && outer->shown();
    outer->do_callback();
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
            group.add_control(*action, 0, 0, 65, 60);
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
            ribbon->layout();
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
            require(ribbon->h() == 130 + Fl::scrollbar_size(), "Overflow clipped caption or reserved incorrect scrollbar height");
            home.reveal(*far); Fl::check();
            require(home.scroll().xposition() > 0 && far->x() >= home.scroll().x() &&
                far->x() + far->w() <= home.scroll().x() + home.scroll().w(), "Overflow action cannot be revealed");
            ribbon->resize(0, 0, 1600, 166); Fl::check();
            require(ribbon->h() == 130, "Wide ribbon retained unused bottom scrollbar space");
            if (home.scroll().xposition() != 0) throw std::runtime_error("Wide resize retained offset=" + std::to_string(home.scroll().xposition()) +
                " scroll-width=" + std::to_string(home.scroll().w()) + " first-group-width=" + std::to_string(group.w()));
            Fl::focus(action); ribbon->collapsed(true);
            require(ribbon->h() == 30 && !home.scroll().visible() && Fl::focus() == &ribbon->tabs(),
                "Collapsed ribbon retained content or hidden keyboard focus");
            right(ribbon->tabs());
            require(ribbon->h() == 130 && home.scroll().visible() && action->value() == 1,
                "Native tab selection did not expand or retain control state");
            ribbon->available(context, false); // Hidden pages must also be destroyed.
            window.hide();
        }
        require(deaths == 1, "Transferred controls were leaked or destroyed twice");
        {
            Fl_Double_Window window(900, 260, "Ribbon composition contracts");
            auto* ribbon = new Ribbon(0, 0, 900);
            auto& page = ribbon->add_page("Home");
            auto& commands = page.add_group("Commands");
            commands.collapse_priority(10);
            auto& large = commands.add_column(72);
            int clicks = 0, menu_clicks = 0;
            auto* action = new LifetimeButton(deaths);
            action->copy_label("Action");
            action->callback([](Fl_Widget*, void* p) { ++*static_cast<int*>(p); }, &clicks);
            auto* supplied_menu = new Fl_Menu_Button(0,0,1,1);
            supplied_menu->box(FL_FLAT_BOX);
            auto* split = new SplitButton(*action,*supplied_menu);
            require(&split->menu() == supplied_menu && supplied_menu->parent() == split && supplied_menu->box() == FL_FLAT_BOX,
                "Split action did not retain the supplied native menu and theme");
            split->menu().add("Alternative", 0, [](Fl_Widget*, void* p) { ++*static_cast<int*>(p); }, &menu_clicks);
            large.add_control(*split, 3);
            auto& small = commands.add_column(90, 2);
            auto* toggle = new Fl_Button(0, 0, 1, 1, "Bold");
            toggle->type(FL_TOGGLE_BUTTON); toggle->value(1);
            small.add_control(*toggle);
            auto* choice = new Fl_Choice(0, 0, 1, 1);
            choice->add("One|Two"); choice->value(1);
            small.add_control(*choice);
            int dialogs = 0;
            auto* launcher = new DialogLauncher(0,0,16,16,"More settings");
            launcher->callback([](Fl_Widget*,void* p) { ++*static_cast<int*>(p); },&dialogs);
            commands.launcher(*launcher); launcher->do_callback();
            require(dialogs == 1 && launcher->parent() == &commands && launcher->w() == 16 && launcher->h() == 16,
                "Dialog launcher lost native callback or caption-corner ownership");
            auto* rejected = new Fl_Button(0, 0, 1, 1);
            rejects([&] { small.add_control(*rejected); });
            require(rejected->parent() == &window, "Full column changed rejected control ownership");
            rejects([&] { commands.add_control(*rejected, 0, 0, 20, 20); });
            require(split->h() == 64 && toggle->h() == 31 && choice->y() == toggle->y() + 33,
                "Automatic large/two-row geometry is wrong");
            auto& styles = page.add_group("Styles");
            styles.collapse_priority(20);
            auto& column = styles.add_column(250);
            auto* gallery = new Gallery(0, 0, 250, 76);
            column.add_control(*gallery, 3);
            Fl_Button* final = nullptr;
            for (int i = 0; i < 5; ++i) {
                auto* item = new GalleryItem(0, 0, 1, 1, ("Style " + std::to_string(i)).c_str());
                item->preview("AaBbCc", FL_HELVETICA, 18);
                final = item;
                gallery->add_item(*final, 88);
            }
            window.end(); window.show(); ribbon->layout(); Fl::check();
            require(!page.compact(commands) && !page.compact(styles), "Wide ribbon unexpectedly compacted");
            action->do_callback();
            require(clicks == 1 && menu_clicks == 0, "Split main action also invoked menu");
            bool native_menu = false;
            Fl::add_timeout(.02, dismiss_menu, &native_menu);
            const auto* picked = split->menu().popup();
            Fl::remove_timeout(dismiss_menu, &native_menu);
            require(native_menu && !picked && menu_clicks == 0 && clicks == 1, "Native split menu cancel invoked an action");
            Fl::focus(final); gallery->handle(FL_KEYUP);
            require(gallery->xposition() > 0 && final->x() + final->w() <= gallery->x() + gallery->w(), "Gallery cannot reveal focused overflow");
            ribbon->resize(0, 0, 360, 166); Fl::check();
            require(page.compact(styles) && !page.compact(commands), "Collapse priority was not respected");
            require(Fl::focus() && Fl::focus()->visible_r() && !styles.contains(Fl::focus()), "Compaction left focus in hidden controls");
            ribbon->resize(0, 0, 210, 166); Fl::check();
            require(page.compact(commands), "Narrow ribbon did not compact commands");
            PanelProbe probe{&commands, action};
            Fl::add_timeout(.02, inspect_panel, &probe);
            page.open(commands);
            Fl::remove_timeout(inspect_panel, &probe);
            require(probe.observed && clicks == 2 && commands.parent() == &page.scroll() && !commands.visible(),
                "Panel did not reuse real controls or restore compact ownership");
            require(toggle->value() == 1 && choice->value() == 1, "Compaction lost native control state");
            bool escaped = false;
            Fl::add_timeout(.02, escape_panel, &escaped);
            page.open(commands);
            Fl::remove_timeout(escape_panel, &escaped);
            require(escaped && clicks == 2 && commands.parent() == &page.scroll(), "Panel Escape invoked an action or lost ownership");
            ribbon->resize(0, 0, 900, 166); Fl::check();
            require(!page.compact(commands) && commands.visible() && action->w() == 72 && split->h() == 64,
                "Expanding failed to restore layout/state");
            int selected = 0;
            final->callback([](Fl_Widget*, void* context) { ++*static_cast<int*>(context); }, &selected);
            delegated = Fl::event_dispatch(); Fl::event_dispatch(host_dispatch);
            for (int mode : {0, 1, 3, 2}) {
                GalleryProbe probe{&window, final, mode};
                Fl::add_timeout(.02, inspect_gallery, &probe);
                gallery->popup(3);
                Fl::remove_timeout(inspect_gallery, &probe);
                require(probe.observed && final->parent() == &gallery->scroll() && final->w() == 88 &&
                    Fl::event_dispatch() == host_dispatch, "Gallery popup lost controls, geometry or host dispatcher");
                require(selected == (mode == 2 ? 1 : 0), "Gallery cancel applied an item or Enter failed to activate it");
            }
            Fl::event_dispatch(delegated);
            require(forwarded > 0 && final->value(), "Gallery dispatcher did not chain host or retain selected item");
            auto& context_item = *static_cast<GalleryItem*>(final);
            int contexts = 0;
            context_item.context_menu([&](GalleryItem&) { ++contexts; return false; });
            const int saved_key = Fl::e_keysym, saved_state = Fl::e_state;
            for (const int key : {FL_Button+FL_RIGHT_MOUSE,FL_Menu,FL_F+10}) {
                Fl::e_keysym = key; Fl::e_state = key == FL_F+10 ? FL_SHIFT : 0;
                require(context_item.handle(key == FL_Button+FL_RIGHT_MOUSE ? FL_PUSH : FL_KEYDOWN) == 1,
                        "Context gesture was not handled");
                if (key == FL_Button+FL_RIGHT_MOUSE) {
                    context_item.handle(FL_DRAG); context_item.handle(FL_RELEASE);
                    require(selected == 1,"Releasing a right-click activated the primary style action");
                }
            }
            Fl::e_keysym = saved_key; Fl::e_state = saved_state;
            require(contexts == 3 && selected == 1 && final->value(),"Context gesture activated or changed a tile");
            context_item.context_menu([&](GalleryItem&) { ++contexts; gallery->visible(context_item,false); return true; });
            ContextProbe context_probe{&context_item};
            Fl::add_timeout(.02,context_in_gallery,&context_probe); gallery->popup(3);
            Fl::remove_timeout(context_in_gallery,&context_probe);
            require(context_probe.handled && contexts == 4 && selected == 1 && final->parent() == &gallery->scroll(),
                    "Chosen context action failed to dismiss and restore the expanded gallery");
            require(!context_item.visible() && !gallery->visible(context_item),"Popup restoration lost a membership change made by a context action");
            context_item.context_menu({});
            gallery->visible(context_item,false); gallery->reveal(context_item);
            require(!gallery->visible(context_item) && !context_item.visible() && selected == 1,"Hiding membership activated or destroyed a tile");
            gallery->visible(context_item,true);
            require(gallery->visible(context_item) && context_item.visible() && selected == 1,"Restoring membership lost the real tile");
            Fl_Button unmanaged(0,0,1,1);
            rejects([&] { gallery->visible(unmanaged,false); });
            rejects([&] { (void)gallery->visible(unmanaged); });
            ribbon->resize(0, 0, 360, 166); Fl::check();
            NestedProbe nested{gallery, final, &window};
            Fl::add_timeout(.02, inspect_nested_gallery, &nested);
            page.open(styles);
            Fl::remove_timeout(inspect_nested_gallery, &nested);
            require(nested.observed && selected == 1 && final->parent() == &gallery->scroll(), "Nested gallery dismissal lost outer panel or authored a selection");
            window.hide();
        }
        require(deaths == 2, "Flyout controls were leaked or destroyed twice");
        {
            Fl_Double_Window host(160,80);
            auto* action = new Fl_Button(0,0,40,28);
            auto* menu = new SpecializedMenu;
            auto* split = new SplitButton(*action,*menu,false); split->resize(12,12,80,28);
            host.end();
            const int old_key = Fl::e_keysym, old_state = Fl::e_state;
            Fl::e_keysym = FL_Down; Fl::e_state = FL_ALT;
            require(split->handle(FL_KEYDOWN) == 1 && menu->calls == 1,"Split did not delegate to a specialized chooser menu");
            menu->deactivate(); split->handle(FL_KEYDOWN);
            require(menu->calls==1,"Disabled split menu received Alt+Down");
            menu->activate(); action->deactivate();
            require(split->handle(FL_KEYDOWN)==1 && menu->calls==2,"Active menu became inaccessible with a disabled primary action");
            Fl::e_keysym = old_key; Fl::e_state = old_state;
        }
        std::cout << "PASS native ribbon parenting, callbacks, keyboard tabs, contextual pages, overflow and collapse\n";
        return 0;
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
