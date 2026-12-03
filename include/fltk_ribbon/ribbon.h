// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <FL/Fl_Group.H>
#include <FL/Fl_Scroll.H>
#include <FL/Fl_Tabs.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Menu_Button.H>
#include <string>
#include <vector>
#include <functional>

namespace fltk_ribbon {
class Gallery;

// goal: Identify further settings with one font-independent corner/diagonal glyph.
// pre: GUI thread; parent ownership and callbacks follow ordinary Fl_Button rules.
// result: The optional label is copied as a tooltip, not painted as button text.
// internals: Native press/keyboard handling and theme box; only the mark is custom.
// Hosts retain callbacks/tooltips/theme properties; CSS may style the base box.
class DialogLauncher : public Fl_Button {
public:
    DialogLauncher(int x,int y,int width,int height,const char* label = nullptr);
    int handle(int event) override;
protected:
    void draw() override;
private:
    bool hovered_ = false;
};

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
//            A specialized menu handles Alt+Down first; ordinary menus fall back
//            to their native popup. This supports reusable palette controls.
class SplitButton : public Fl_Group {
public:
    SplitButton(Fl_Button& action, bool large = true);
    // Transfers both native controls; supplied menu keeps its theme and callbacks.
    SplitButton(Fl_Button& action, Fl_Menu_Button& menu, bool large = true);
    Fl_Button& action() noexcept { return *action_; }
    Fl_Menu_Button& menu() noexcept { return *menu_; }
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
private:
    Fl_Button* action_;
    Fl_Menu_Button* menu_;
    bool large_;
};

// goal: Draw a flat selectable preview tile with an independent caption below.
// pre: GUI thread; host supplies illustrative preview text/font, not a document.
// result: Copied caption/sample; native button keyboard/callback/value semantics.
// internals: Separate sample/caption drawing; frame appears for hover/focus/selection.
class GalleryItem : public Fl_Button {
public:
    GalleryItem(int x, int y, int width, int height, const char* caption);
    // Copies text. Font size 1..96; invalid size leaves the previous preview intact.
    void preview(const char* text, Fl_Font font, int size);
    // Host menu hook, separate from activation. Return true after choosing an
    // action to close an expanded gallery; defer structural edits until return.
    void context_menu(std::function<bool(GalleryItem&)> callback);
    // A flat list row may use the caption as its preview, or an ordinary borrowed
    // Fl_Widget image. Host owns image lifetime; activation behavior is unchanged.
    void list_row(bool value);
    int handle(int event) override;
protected:
    void draw() override;
private:
    friend class Gallery;
    std::string sample_ = "AaBbCc";
    Fl_Font sample_font_ = FL_HELVETICA;
    int sample_size_ = 18;
    bool hovered_ = false;
    bool pressing_ = false;
    bool context_press_ = false;
    int before_press_ = 0;
    Gallery* gallery_ = nullptr; // Borrowed owner; activation dismisses its popup.
    std::function<bool(GalleryItem&)> context_;
    bool list_row_ = false;
};

// goal: Present host-provided native preview items in a horizontal gallery.
// pre: GUI thread; heap buttons transfer; widths 32..512 logical pixels.
// result: Native values/callbacks retained; overflow scrolls, focused items reveal.
class Gallery : public Fl_Group {
public:
    using Fl_Group::visible;
    Gallery(int x, int y, int width, int height);
    void add_item(Fl_Button& item, int width);
    // Membership is host UI state, not item destruction or a primary callback.
    // Unknown items throw. A membership change safely closes an expanded popup.
    void visible(Fl_Button& item,bool value);
    bool visible(const Fl_Button& item) const;
    void layout();
    // Expand the same items into a screen-bounded grid (1..8 preferred columns).
    // GalleryItem activation closes; Escape/outside cancel without a callback.
    // A scoped dispatcher chains/restores the host dispatcher; do not replace it
    // or destroy/reparent managed objects while popup() is active. No nested galleries.
    void popup(int columns = 5);
    void reveal(const Fl_Widget& item);
    Fl_Button& expander() noexcept { return *expander_; }
    Fl_Scroll& scroll() noexcept { return *strip_; }
    int xposition() const noexcept { return strip_->xposition(); }
    void resize(int x, int y, int width, int height) override;
    int handle(int event) override;
private:
    friend class GalleryItem;
    void dismiss();
    struct Item { Fl_Button* widget; int width; bool visible = true; };
    std::vector<Item> items_;
    Fl_Scroll* strip_;
    Fl_Button* previous_;
    Fl_Button* next_;
    Fl_Button* expander_;
    Fl_Window* popup_ = nullptr;
};

// goal: Group ordinary host controls above one caption in a ribbon page.
// pre: GUI thread; heap controls transfer to FLTK parenting, never a second owner.
// result: Native callbacks, shortcuts, toggle/value and tooltip behavior are retained.
// internals: Fixed measured group width; host places small/large controls in its
//            64-pixel content band. Page scrolling keeps wide groups reachable.
class Group : public Fl_Group {
public:
    Group(int x, int y, int width, const char* caption);
    // Coordinates are relative to the content band, excluding six-pixel padding.
    // Valid controls fit width-12 by 64; invalid placement throws before reparenting.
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
    bool overflow_ = false;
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
    Ribbon(int x, int y, int width, int height = 130);
    Page& add_page(const char* caption);
    Page* selected() const noexcept;
    void select(Page& page); // No action callback; a fitted height change notifies.
    void available(Page& page, bool value); // Reject foreign pages; restore a safe selection.
    bool available(const Page& page) const;
    void collapsed(bool value); // Resize to preferred height and notify host on change.
    bool collapsed() const noexcept { return collapsed_; }
    // Fit the 88-pixel groups; reserve extra height only for actual page overflow.
    int preferred_height() const noexcept;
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
