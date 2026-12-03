// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>

namespace fltk_ribbon {
namespace {
class CompactButton : public Fl_Button {
public:
    CompactButton() : Fl_Button(0, 0, 1, 1) { align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE | FL_ALIGN_WRAP); }
protected:
    // Keep native button states/focus; only add the compact-group indicator.
    void draw() override {
        Fl_Button::draw();
        fl_color(active_r() ? labelcolor() : fl_inactive(labelcolor()));
        const int middle = x() + w() / 2;
        fl_polygon(middle - 4, y() + h() - 12, middle + 4, y() + h() - 12, middle, y() + h() - 8);
    }
};

// A normal modal FLTK panel supports nested native menus/dialogs without grabbing
// or replacing global event dispatch. Its close button and Escape are cancellation.
class Panel : public Fl_Double_Window {
public:
    Panel(int width, int height, const char* caption) : Fl_Double_Window(width, height, caption) {}
    // A host action can return focus to its editor; dismiss after native dispatch.
    int handle(int event) override {
        const int handled = Fl_Double_Window::handle(event);
        if ((event == FL_RELEASE || event == FL_KEYDOWN) && Fl::focus() && !contains(Fl::focus()) && Fl::modal() == this) hide();
        return handled;
    }
};
}

// Close construction groups so following host controls cannot acquire a hidden owner.
Page::Page(int x, int y, int width, int height, const char* caption) : Fl_Group(x, y, width, height) {
    copy_label(caption);
    box(FL_FLAT_BOX);
    clip_children(1);
    resizable(nullptr);
    scroll_ = new Fl_Scroll(x + 5, y + 5, std::max(1, width - 10), std::max(1, height - 10));
    scroll_->type(Fl_Scroll::HORIZONTAL);
    scroll_->box(FL_FLAT_BOX);
    scroll_->end();
    end();
}

// Keep stable group and compact-button identities; no duplicate command state.
Group& Page::add_group(const char* caption, int width) {
    if (width < 24 || width > 4096) throw std::invalid_argument("Ribbon group width must be 24..4096");
    auto* saved = Fl_Group::current();
    scroll_->begin();
    auto* group = new Group(0, 0, width, caption);
    auto* compact = new CompactButton;
    compact->hide();
    compact->callback([](Fl_Widget* widget, void* context) {
        auto& page = *static_cast<Page*>(context);
        for (auto& entry : page.groups_) if (entry.compact == widget) { page.open(*entry.group); return; }
    }, this);
    Fl_Group::current(saved);
    groups_.push_back({group, compact});
    layout();
    return *group;
}

// Collapse high-priority/rightmost groups first. Noncollapsible groups and cases
// below the compact minimum retain native horizontal overflow as a safe fallback.
void Page::layout() {
    int total = 0;
    for (auto& entry : groups_) { total += entry.group->w() + 4; entry.folded = false; }
    while (total > scroll_->w()) {
        Entry* candidate = nullptr;
        for (auto& entry : groups_) {
            if (entry.folded || entry.group->collapse_priority() < 0 || entry.group->w() <= 90) continue;
            if (!candidate || entry.group->collapse_priority() >= candidate->group->collapse_priority()) candidate = &entry;
        }
        if (!candidate) break;
        candidate->folded = true;
        total -= candidate->group->w() - 90;
    }
    overflow_ = total > scroll_->w();
    const int offset = std::clamp(scroll_->xposition(), 0, std::max(0, total - scroll_->w()));
    scroll_->scroll_to(offset, 0);
    int left = scroll_->x() - offset;
    for (auto& entry : groups_) {
        auto& group = *entry.group;
        auto& compact = *entry.compact;
        compact.copy_label(group.label());
        compact.copy_tooltip(group.label());
        compact.color(group.color());
        compact.labelcolor(group.labelcolor());
        compact.labelfont(group.labelfont());
        compact.labelsize(group.labelsize());
        if (open_ != &group) {
            const bool focused = group.contains(Fl::focus());
            group.resize(left, scroll_->y() + 2, group.w(), 88);
            if (entry.folded) { compact.show(); group.hide(); if (focused) compact.take_focus(); }
            else group.show();
        }
        compact.resize(left + 2, scroll_->y() + 6, 86, 64);
        if (entry.folded) compact.show(); else compact.hide();
        left += (entry.folded ? 90 : group.w()) + 4;
    }
    scroll_->redraw();
}

void Page::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height);
    scroll_->resize(x + 5, y + 5, std::max(1, width - 10), std::max(1, height - 10));
    layout();
}

bool Page::compact(const Group& group) const {
    for (const auto& entry : groups_) if (entry.group == &group) return entry.folded;
    throw std::invalid_argument("Ribbon group belongs to another page");
}

// Temporarily transfer the real group into a bounded panel, then restore ownership
// even if event processing throws. The host must keep this page/group alive.
void Page::open(Group& group) {
    if (!compact(group) || open_) return;
    Fl_Button* compact_button = nullptr;
    for (const auto& entry : groups_) if (entry.group == &group) compact_button = entry.compact;
    const int anchor_x = window()->x_root() + compact_button->x();
    const int anchor_y = window()->y_root() + compact_button->y() + compact_button->h();
    int sx, sy, sw, sh;
    Fl::screen_work_area(sx, sy, sw, sh, anchor_x, anchor_y);
    auto* saved = Fl_Group::current();
    Panel panel(std::min(group.w() + 12, sw), std::min(146, sh), group.label());
    panel.color(group.color());
    panel.border(0);
    auto* close = new Fl_Button(panel.w() - 28, 3, 24, 22);
    close->copy_label("×");
    close->color(group.color());
    close->labelcolor(group.labelcolor());
    close->callback([](Fl_Widget*, void* context) { static_cast<Panel*>(context)->hide(); }, &panel);
    auto* contents = new Fl_Scroll(0, 28, panel.w(), panel.h() - 28);
    contents->type(Fl_Scroll::HORIZONTAL);
    contents->color(group.color());
    contents->end();
    panel.callback([](Fl_Widget* widget, void*) { widget->hide(); });
    panel.end();
    Fl_Group::current(saved);
    panel.position(std::clamp(anchor_x, sx, std::max(sx, sx + sw - panel.w())),
                   std::clamp(anchor_y, sy, std::max(sy, sy + sh - panel.h())));
    open_ = &group;
    contents->add(group);
    group.resize(6, 30, group.w(), 88);
    group.show();
    const auto restore = [&] {
        auto* focus = Fl::focus();
        const bool return_to_trigger = !focus || panel.contains(focus);
        panel.hide();
        scroll_->add(group);
        open_ = nullptr;
        layout();
        if (return_to_trigger) compact_button->take_focus();
        else focus->take_focus();
    };
    try {
        panel.set_modal();
        panel.show();
        close->take_focus();
        while (panel.shown()) Fl::wait();
    } catch (...) { restore(); throw; }
    restore();
}

// Reveal compact triggers instead of scrolling a hidden expanded group's bounds.
void Page::reveal(const Fl_Widget& control) {
    if (!scroll_->contains(&control)) {
        if (open_ && open_->contains(&control)) return;
        throw std::invalid_argument("Control does not belong to this ribbon page");
    }
    const Fl_Widget* target = &control;
    for (const auto& entry : groups_) if (entry.folded && entry.group->contains(&control)) target = entry.compact;
    int offset = scroll_->xposition();
    if (target->x() < scroll_->x()) offset -= scroll_->x() - target->x() + 3;
    else if (target->x() + target->w() > scroll_->x() + scroll_->w() - 4) offset += target->x() + target->w() - scroll_->x() - scroll_->w() + 4;
    scroll_->scroll_to(std::max(0, offset), 0);
    layout();
}
} // namespace fltk_ribbon
