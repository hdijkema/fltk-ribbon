// SPDX-License-Identifier: LGPL-2.1-or-later
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <algorithm>
#include <stdexcept>

namespace fltk_ribbon {
// The fixed band divides into equal rows; host controls retain native sizing.
Column::Column(int x, int y, int width, int rows) : Fl_Group(x, y, width, 76), rows_(rows) {
    if (rows < 1 || rows > 3) throw std::invalid_argument("Ribbon column needs 1..3 rows");
    resizable(nullptr);
    end();
}

// Validate capacity before parenting so a failed insertion keeps its old owner.
void Column::add_control(Fl_Widget& control, int rows) {
    if (control.contains(this) || rows < 1 || rows > rows_ - used_)
        throw std::invalid_argument("Ribbon column needs 1..3 available rows");
    Fl_Group::add(control);
    const int step = 78 / rows_;
    control.resize(x(), y() + used_ * step, w(), rows * step - 2);
    used_ += rows;
    init_sizes();
}

// Keep the host button itself so shortcuts, SVG ownership and toggles survive.
SplitButton::SplitButton(Fl_Button& action, bool large)
    : Fl_Group(0, 0, 1, 1), action_(&action), large_(large) {
    add(action);
    menu_ = new Fl_Menu_Button(0, 0, 1, 1);
    menu_->tooltip("More options");
    resizable(nullptr);
    end();
}

// Use native menu handling for cancellation, keyboard selection and submenu grabs.
void SplitButton::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height);
    if (large_) {
        const int arrow = std::min(20, height / 2);
        action_->resize(x, y, width, height - arrow);
        menu_->resize(x, y + height - arrow, width, arrow);
    } else {
        const int arrow = std::min(20, width / 2);
        action_->resize(x, y, width - arrow, height);
        menu_->resize(x + width - arrow, y, arrow, height);
    }
    init_sizes();
}

// Let the main control retain normal keys; Alt+Down explicitly enters its menu.
int SplitButton::handle(int event) {
    if (event == FL_KEYDOWN && Fl::event_key() == FL_Down && Fl::event_state(FL_ALT) && active_r()) {
        menu_->popup();
        return 1;
    }
    return Fl_Group::handle(event);
}

// Native scrollbars and focus traversal avoid a second gallery input model.
Gallery::Gallery(int x, int y, int width, int height) : Fl_Scroll(x, y, width, height) {
    type(Fl_Scroll::HORIZONTAL);
    box(FL_DOWN_BOX);
    end();
}

// Buttons remain ordinary owned children, including application preview labels.
void Gallery::add_item(Fl_Button& item, int width) {
    if (width < 32 || width > 512 || item.contains(this)) throw std::invalid_argument("Invalid ribbon gallery item");
    Fl_Group::add(item);
    item.resize(0, 0, width, 1);
    items_.push_back(&item);
    layout();
}

// Reserve scrollbar height even when hidden so previews do not jump on resize.
void Gallery::layout() {
    int total = 4;
    for (auto* item : items_) total += item->w() + 3;
    const int offset = std::clamp(xposition(), 0, std::max(0, total - w()));
    scroll_to(offset, 0);
    int left = x() + 3 - offset;
    for (auto* item : items_) {
        item->resize(left, y() + 3, item->w(), std::max(1, h() - Fl::scrollbar_size() - 6));
        left += item->w() + 3;
    }
    redraw();
}

void Gallery::resize(int x, int y, int width, int height) {
    Fl_Scroll::resize(x, y, width, height);
    layout();
}

// Native Tab traversal remains authoritative; reveal the newly focused preview.
int Gallery::handle(int event) {
    const int handled = Fl_Scroll::handle(event);
    auto* focused = Fl::focus();
    if (focused && contains(focused)) {
        int offset = xposition();
        if (focused->x() < x() + 3) offset -= x() + 3 - focused->x();
        if (focused->x() + focused->w() > x() + w() - 3) offset += focused->x() + focused->w() - x() - w() + 3;
        if (offset != xposition()) { scroll_to(std::max(0, offset), 0); layout(); }
    }
    return handled;
}
} // namespace fltk_ribbon
