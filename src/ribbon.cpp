// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace fltk_ribbon {

Group::Group(int x, int y, int width, const char* caption) : Fl_Group(x, y, width, 88) {
    copy_label(caption); align(FL_ALIGN_INSIDE); box(FL_FLAT_BOX); resizable(nullptr); clip_children(1); end();
}

// Keep application controls native and validate before transferring their owner.
void Group::add_control(Fl_Widget& control, int left, int top, int width, int height) {
    if (!columns_.empty() || control.contains(this) || left < 0 || top < 0 || width <= 0 || height <= 0 ||
        left > w() - 12 - width || top > 64 - height)
        throw std::invalid_argument("Ribbon control must fit its group's content band");
    Fl_Group::add(control);
    control.resize(x() + 6 + left, y() + 4 + top, width, height);
    redraw();
}

// Automatic columns derive the expanded width from actual controls, not host x/y.
Column& Group::add_column(int width, int rows) {
    if (rows < 1 || rows > 3 || width < 24 || width > 1024 || (columns_.empty() && children()))
        throw std::invalid_argument("Use columns or manual placement in one ribbon group");
    int left = 6;
    for (auto* column : columns_) left += column->w() + 4;
    if (left + width + 6 > 4096) throw std::invalid_argument("Ribbon group exceeds 4096 pixels");
    auto* saved = Fl_Group::current();
    begin();
    auto* column = new Column(x() + left, y() + 4, width, rows);
    Fl_Group::current(saved);
    columns_.push_back(column);
    resize(x(), y(), left + width + 6, h());
    init_sizes();
    return *column;
}

// A caption action is still a native host button with its own callback/lifetime.
void Group::launcher(Fl_Button& button) {
    if (button.contains(this)) throw std::invalid_argument("Invalid ribbon launcher");
    Fl_Group::add(button);
    button.resize(x() + w() - 21, y() + h() - 21, 16, 16);
    init_sizes();
}

// Native controls draw themselves; only the caption and group separator are new.
void Group::draw() {
    const bool full = (damage() & ~FL_DAMAGE_CHILD) != 0;
    if (full) draw_box();
    draw_children();
    if (!full) return;
    fl_color(fl_color_average(labelcolor(), color(), .3f));
    fl_line(x() + w() - 1, y() + 4, x() + w() - 1, y() + h() - 6);
    // The text baseline meets the launcher's bottom stroke, at 90% caption size.
    fl_color(labelcolor()); fl_font(labelfont(), std::max(8,(std::max(10,labelsize()-2)*9+5)/10));
    if (label()) {
        fl_push_clip(x()+4,y()+h()-22,w()-8,21);
        fl_draw(label(),static_cast<int>(std::lround(x()+(w()-fl_width(label()))/2)),y()+h()-9);
        fl_pop_clip();
    }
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
        else {
            const int old_height = ribbon.h();
            ribbon.layout();
            if (ribbon.h() == old_height) ribbon.do_callback();
        }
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

// Keep scrollbar clearance only when compact groups still exceed page width.
int Ribbon::preferred_height() const noexcept {
    if (collapsed_) return 30;
    const auto* page = selected();
    if (!page || !page->overflow_) return 130;
    const int local_size = page->scroll_->scrollbar_size();
    return 130 + (local_size ? local_size : Fl::scrollbar_size());
}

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
    const int old_height = h();
    layout();
    if (h() == old_height) do_callback();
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
// pane backgrounds, while the tabs retain the host's selection accent. Fit height
// after width/compaction is known, then notify the host only on a real change.
void Ribbon::layout() {
    tabs_->resize(x(), y(), w(), h());
    for (const auto& entry : pages_) {
        auto& page = *entry.page;
        page.resize(x(), y() + 30, w(), std::max(1, h() - 30));
        page.selection_color(page.color());
        if (collapsed_) page.scroll_->hide(); else page.scroll_->show();
    }
    const int fitted = preferred_height();
    const bool height_changed = h() != fitted;
    if (height_changed) {
        Fl_Widget::resize(x(), y(), w(), fitted);
        tabs_->resize(x(), y(), w(), fitted);
        for (const auto& entry : pages_) entry.page->resize(x(), y() + 30, w(), std::max(1, fitted - 30));
    }
    tabs_->redraw(); redraw();
    if (height_changed) do_callback();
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
