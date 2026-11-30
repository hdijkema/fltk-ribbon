// SPDX-License-Identifier: LGPL-2.1-or-later
#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Scroll.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Button.H>
#include <vector>

namespace fltk_ribbon {

// goal: Stack native controls in one, two or three rows without pixel coordinates.
// pre: GUI thread, heap controls; row spans must fit the column's remaining rows.
// result: Parenting transfers only after validation. Callbacks/state are retained.
class Column : public Fl_Group {
public:
    Column(int x, int y, int width, int rows = 3);
    void add_control(Fl_Widget& control, int rows = 1);
private:
    int used_ = 0;
    int rows_;
};

// goal: Combine a host's native action button with a separate native menu arrow.
// pre: The heap action transfers to this group; menu items use normal FLTK lifetimes.
// result: Main click invokes only the action; arrow/Alt+Down opens Fl_Menu_Button.
// internals: No callback forwarding or command model; the two children own their
//            callbacks. large puts the arrow below, small beside the action.
class SplitButton : public Fl_Group {
public:
    SplitButton(Fl_Button& action, bool large = true);
    Fl_Button& action() noexcept { return *action_; }
    Fl_Menu_Button& menu() noexcept { return *menu_; }
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
private:
    Fl_Button* action_;
    Fl_Menu_Button* menu_;
    bool large_;
};

// goal: Present host-provided native preview buttons in a horizontal gallery.
// pre: GUI thread; heap buttons transfer; widths 32..512 logical pixels.
// result: Native values/callbacks retained; overflow scrolls, focused items reveal.
class Gallery : public Fl_Scroll {
public:
    Gallery(int x, int y, int width, int height);
    void add_item(Fl_Button& item, int width);
    void layout();
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
private:
    std::vector<Fl_Button*> items_;
};

// goal: Group ordinary host controls above one caption in a ribbon page.
// pre: GUI thread; heap controls transfer to FLTK parenting, never a second owner.
// result: Native callbacks, shortcuts, toggle/value and tooltip behavior are retained.
// internals: Fixed measured group width; host places small/large controls in its
//            76-pixel content band. Page scrolling keeps wide groups reachable.
class Group : public Fl_Group {
public:
    Group(int x, int y, int width, const char* caption);
    // Coordinates are relative to the content band, excluding six-pixel padding.
    // Valid controls fit width-12 by 76; invalid placement throws before reparenting.
    void add_control(Fl_Widget& control, int left, int top, int width, int height);
    // Automatic columns grow this group's expanded width. Do not mix with manual
    // add_control placement in the same group. Each column owns one to three rows.
    Column& add_column(int width, int rows = 3);
    // Larger priorities collapse first. Negative disables compact presentation.
    void collapse_priority(int value) noexcept { priority_ = value; }
    int collapse_priority() const noexcept { return priority_; }
    // Optional native caption-corner action, e.g. a host's settings dialog.
    void launcher(Fl_Button& button);
protected:
    void draw() override;
private:
    std::vector<Column*> columns_;
    int priority_ = -1;
};

// goal: Own one labeled ribbon page with horizontally scrollable native groups.
// pre: GUI thread; normally created through Ribbon::add_page.
// result: Copied caption, FLTK-owned groups and controls; no application command model.
// internals: A five-pixel inset protects the native tab border; Fl_Scroll handles
//            overflow. Group widths remain fixed during window resizing.
class Page : public Fl_Group {
public:
    Page(int x, int y, int width, int height, const char* caption);
    Group& add_group(const char* caption, int width);
    Group& add_group(const char* caption) { return add_group(caption, 24); }
    void resize(int x, int y, int width, int height) override;
    void layout();
    // Scroll a descendant control into view, without activating it or changing focus.
    void reveal(const Fl_Widget& control);
    bool compact(const Group& group) const;
    // Open the same controls in a bounded modal panel. Close/Escape dismiss the
    // panel without invoking an action. No control cloning or callback forwarding.
    // Callbacks must not destroy/reparent ribbon objects while this call is active.
    void open(Group& group);
    Fl_Scroll& scroll() noexcept { return *scroll_; }
private:
    friend class Ribbon;
    Fl_Scroll* scroll_;
    struct Entry { Group* group; Fl_Button* compact; bool folded = false; };
    std::vector<Entry> groups_; // Borrowed FLTK children, never separately deleted.
    Group* open_ = nullptr;
};

// goal: Reusable native ribbon with pages, groups, overflow and collapsed mode.
// pre: GUI thread; host owns actions, translation, themes and document state.
// result: Child ownership follows FLTK. Page references live until ribbon destruction.
//         Callback reports native page selection, availability or collapse changes;
//         host may resize its workspace using preferred_height(). No document edits.
// internals: Fl_Tabs supplies keyboard/mnemonics and its overflow pulldown. Unavailable
//            pages remain owned but outside the tabs, retaining controls/state.
class Ribbon : public Fl_Group {
public:
    Ribbon(int x, int y, int width, int height = 166);
    Page& add_page(const char* caption);
    Page* selected() const noexcept;
    void select(Page& page); // Available owned page; no synthetic callback.
    void available(Page& page, bool value); // Reject foreign pages; restore a safe selection.
    bool available(const Page& page) const;
    void collapsed(bool value); // Resize to preferred height and notify host on change.
    bool collapsed() const noexcept { return collapsed_; }
    int preferred_height() const noexcept { return collapsed_ ? 30 : 166; }
    void layout(); // After host label/theme changes; no document/input side effects.
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
    Fl_Tabs& tabs() noexcept { return *tabs_; } // Native focus/keyboard access.
private:
    struct Entry { Page* page; bool available; };
    Fl_Tabs* tabs_;
    std::vector<Entry> pages_;
    bool collapsed_ = false;
};
} // namespace fltk_ribbon
