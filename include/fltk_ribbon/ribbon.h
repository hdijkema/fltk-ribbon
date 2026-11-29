// SPDX-License-Identifier: LGPL-2.1-or-later
#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Scroll.H>
#include <FL/Fl_Tabs.H>
#include <vector>

namespace fltk_ribbon {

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
protected:
    void draw() override;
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
    void resize(int x, int y, int width, int height) override;
    void layout();
    // Scroll a descendant control into view, without activating it or changing focus.
    void reveal(const Fl_Widget& control);
    Fl_Scroll& scroll() noexcept { return *scroll_; }
private:
    friend class Ribbon;
    Fl_Scroll* scroll_;
    std::vector<Group*> groups_; // Borrowed FLTK children, never separately deleted.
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
