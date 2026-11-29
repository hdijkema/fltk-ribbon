// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>

namespace fltk_ribbon {

Group::Group(int x, int y, int width, const char* caption) : Fl_Group(x, y, width, 108) {
    copy_label(caption); box(FL_FLAT_BOX); resizable(nullptr); clip_children(1); end();
}

// Keep application controls native and validate before transferring their owner.
void Group::add_control(Fl_Widget& control, int left, int top, int width, int height) {
    if (control.contains(this) || left < 0 || top < 0 || width <= 0 || height <= 0 ||
        left > w() - 12 - width || top > 76 - height)
        throw std::invalid_argument("Ribbon control must fit its group's content band");
    Fl_Group::add(control);
    control.resize(x() + 6 + left, y() + 4 + top, width, height);
    redraw();
}

// Native controls draw themselves; only the caption and group separator are new.
void Group::draw() {
    draw_box(); draw_children();
    fl_color(fl_color_average(labelcolor(), color(), .3f));
    fl_line(x() + w() - 1, y() + 4, x() + w() - 1, y() + h() - 6);
    fl_color(labelcolor()); fl_font(labelfont(), std::max(10, labelsize() - 2));
    if (label()) fl_draw(label(), x() + 4, y() + h() - 24, w() - 10, 20, FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
}

// Constructors close their groups so subsequent host widgets cannot accidentally
// become children of an implementation detail.
Page::Page(int x, int y, int width, int height, const char* caption) : Fl_Group(x, y, width, height) {
    copy_label(caption); box(FL_FLAT_BOX); clip_children(1); resizable(nullptr);
    scroll_ = new Fl_Scroll(x + 5, y + 5, std::max(1, width - 10), std::max(1, height - 10));
    scroll_->type(Fl_Scroll::HORIZONTAL); scroll_->box(FL_FLAT_BOX); scroll_->end(); end();
}

// Create inside the scroll owner while restoring the host's construction context.
Group& Page::add_group(const char* caption, int width) {
    if (width < 24 || width > 4096) throw std::invalid_argument("Ribbon group width must be 24..4096");
    auto* saved = Fl_Group::current();
    scroll_->begin();
    auto* group = new Group(0, 0, width, caption);
    Fl_Group::current(saved);
    groups_.push_back(group); layout();
    return *group;
}

// A wider window clamps obsolete scroll offsets; narrow windows retain access
// to every group through the standard horizontal scrollbar.
void Page::layout() {
    int total = 0;
    for (auto* group : groups_) total += group->w() + 4;
    const int offset = std::clamp(scroll_->xposition(), 0, std::max(0, total - scroll_->w()));
    scroll_->scroll_to(offset, 0);
    int left = scroll_->x() - offset;
    for (auto* group : groups_) {
        group->resize(left, scroll_->y() + 2, group->w(), 108);
        left += group->w() + 4;
    }
    scroll_->redraw();
}

void Page::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height);
    scroll_->resize(x + 5, y + 5, std::max(1, width - 10), std::max(1, height - 10));
    layout();
}

// Keyboard traversal can reach controls beyond the viewport. Reveal their bounds
// without copying callbacks or altering the host's current action state.
void Page::reveal(const Fl_Widget& control) {
    if (!scroll_->contains(&control)) throw std::invalid_argument("Control does not belong to this ribbon page");
    const int right = scroll_->x() + scroll_->w() - 4;
    int offset = scroll_->xposition();
    if (control.x() < scroll_->x()) offset -= scroll_->x() - control.x() + 3;
    else if (control.x() + control.w() > right) offset += control.x() + control.w() - right;
    scroll_->scroll_to(std::max(0, offset), 0);
    layout();
}

// Native tabs retain their own mnemonics, keyboard dispatch and overflow menu.
Ribbon::Ribbon(int x, int y, int width, int height) : Fl_Group(x, y, width, height) {
    box(FL_FLAT_BOX); clip_children(1); resizable(nullptr);
    tabs_ = new Fl_Tabs(x, y, width, height);
    tabs_->handle_overflow(Fl_Tabs::OVERFLOW_PULLDOWN);
    tabs_->when(FL_WHEN_CHANGED | FL_WHEN_NOT_CHANGED);
    tabs_->callback([](Fl_Widget*, void* context) {
        auto& ribbon = *static_cast<Ribbon*>(context);
        if (ribbon.collapsed()) ribbon.collapsed(false);
        else ribbon.do_callback();
    }, this);
    tabs_->end(); end();
}

// Keep stable page objects while native tabs decide which pane is visible.
Page& Ribbon::add_page(const char* caption) {
    auto* saved = Fl_Group::current();
    tabs_->begin();
    auto* page = new Page(x(), y() + 30, w(), std::max(1, h() - 30), caption);
    Fl_Group::current(saved);
    pages_.push_back({page, true});
    if (pages_.size() > 1) page->hide();
    layout(); return *page;
}

Page* Ribbon::selected() const noexcept { return static_cast<Page*>(tabs_->value()); }

void Ribbon::select(Page& page) {
    if (!available(page)) throw std::invalid_argument("Ribbon page is unavailable");
    tabs_->value(&page); layout();
}

bool Ribbon::available(const Page& page) const {
    for (const auto& entry : pages_) if (entry.page == &page) return entry.available;
    throw std::invalid_argument("Ribbon page belongs to another ribbon");
}

// Remove contextual tabs from native tab enumeration without deleting controls.
// Their hidden owner remains this ribbon; reactivation restores authored tab order.
void Ribbon::available(Page& page, bool value) {
    if (available(page) == value) return;
    const bool focused = page.contains(Fl::focus());
    auto* current = selected();
    for (auto& entry : pages_) if (entry.page == &page) entry.available = value;
    if (value) {
        int index = 0;
        for (const auto& entry : pages_) {
            if (entry.page == &page) break;
            if (entry.available) ++index;
        }
        tabs_->insert(page, index); page.hide();
    } else { Fl_Group::add(page); page.hide(); }
    if (current && current != &page) tabs_->value(current);
    else tabs_->value();
    if (focused) Fl::focus(tabs_);
    layout(); do_callback();
}

// Capture focus before hiding content: FLTK may clear it during hide().
void Ribbon::collapsed(bool value) {
    if (collapsed_ == value) return;
    const bool focused = selected() && selected()->contains(Fl::focus());
    collapsed_ = value;
    resize(x(), y(), w(), preferred_height());
    if (collapsed_ && focused) Fl::focus(tabs_);
    do_callback();
}

// Style values are ordinary FLTK properties. Page selection colors follow their
// pane backgrounds, while the tabs retain the host's selection accent.
void Ribbon::layout() {
    tabs_->resize(x(), y(), w(), h());
    for (const auto& entry : pages_) {
        auto& page = *entry.page;
        page.resize(x(), y() + 30, w(), std::max(1, h() - 30));
        page.selection_color(page.color());
        if (collapsed_) page.scroll_->hide(); else page.scroll_->show();
    }
    tabs_->redraw(); redraw();
}

void Ribbon::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height); layout();
}

int Ribbon::handle(int event) {
    const int handled = Fl_Group::handle(event);
    if (!collapsed_ && selected() && Fl::focus() && selected()->scroll().contains(Fl::focus())) selected()->reveal(*Fl::focus());
    return handled;
}
} // namespace fltk_ribbon
