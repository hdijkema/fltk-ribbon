// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <algorithm>
#include <stdexcept>

namespace fltk_ribbon {
namespace {
// FLTK modal windows block outside clicks before ordinary handlers see them. A
// scoped pre-dispatch hook consumes dismissal, chaining the host for other events.
// Native submenu grabs and other nested modal windows retain their own dispatch.
class PopupDispatch {
public:
    static PopupDispatch* active;
    explicit PopupDispatch(Fl_Window& window) : window_(window), previous_(Fl::event_dispatch()) {
        active = this;
        Fl::event_dispatch(dispatch);
    }
    ~PopupDispatch() { Fl::event_dispatch(previous_); active = nullptr; }
private:
    Fl_Window& window_;
    Fl_Event_Dispatch previous_;
    static int dispatch(int event, Fl_Window* target) {
        auto& self = *active;
        if (!Fl::grab() && Fl::modal() == &self.window_) {
            const int mx = Fl::event_x_root(), my = Fl::event_y_root();
            const bool outside = mx < self.window_.x_root() || my < self.window_.y_root() ||
                mx >= self.window_.x_root() + self.window_.w() || my >= self.window_.y_root() + self.window_.h();
            if (event == FL_PUSH && outside) { self.window_.hide(); return 1; }
            if (event == FL_UNFOCUS && target == &self.window_) self.window_.hide();
        }
        return self.previous_ ? self.previous_(event, target) : Fl::handle_(event, target);
    }
};
PopupDispatch* PopupDispatch::active = nullptr;

// Grid navigation moves focus only. Selection/activation remains a native item
// action; entering another row scrolls it into view without applying its style.
class GridPopup : public Fl_Double_Window {
public:
    GridPopup(int width, int height, const std::vector<Fl_Button*>& items, int columns)
        : Fl_Double_Window(width, height), items_(items), columns_(columns) {
        border(0);
        box(FL_BORDER_BOX);
        viewport = new Fl_Scroll(1, 1, width - 2, height - 2);
        viewport->type(Fl_Scroll::VERTICAL);
        viewport->end();
        end();
        callback([](Fl_Widget* widget, void*) { widget->hide(); });
    }
    int handle(int event) override {
        if (event == FL_KEYDOWN) {
            const int key = Fl::event_key();
            const auto current = std::find(items_.begin(), items_.end(), Fl::focus());
            if (current != items_.end() && (key == FL_Left || key == FL_Right || key == FL_Up || key == FL_Down)) {
                int index = static_cast<int>(current - items_.begin());
                index += key == FL_Left ? -1 : key == FL_Right ? 1 : key == FL_Up ? -columns_ : columns_;
                index = std::clamp(index, 0, static_cast<int>(items_.size()) - 1);
                auto* next = items_[index];
                next->take_focus();
                int offset = viewport->yposition();
                if (next->y() < 3) offset += next->y() - 3;
                else if (next->y() + next->h() > viewport->h() - 3) offset += next->y() + next->h() - viewport->h() + 3;
                viewport->scroll_to(0, std::max(0, offset));
                return 1;
            }
        }
        return Fl_Double_Window::handle(event);
    }
    Fl_Scroll* viewport;
private:
    const std::vector<Fl_Button*>& items_;
    int columns_;
};
}

void Gallery::dismiss() { if (popup_) popup_->hide(); }

// Reparent the actual items into a screen-bounded raster, then restore their strip
// widths/ownership on every exit. Opening/cancelling never invokes item callbacks.
void Gallery::popup(int columns) {
    if (columns < 1 || columns > 8) throw std::invalid_argument("Gallery grid needs 1..8 columns");
    if (popup_ || PopupDispatch::active || items_.empty() || !visible_r() || !active_r()) return;
    int cell_width = 32;
    std::vector<Fl_Button*> buttons;
    for (const auto& item : items_) if (item.visible) { cell_width = std::max(cell_width, item.width); buttons.push_back(item.widget); }
    if (buttons.empty()) return;
    const int anchor_x = window()->x_root() + x(), anchor_y = window()->y_root() + y();
    int sx, sy, sw, sh;
    Fl::screen_work_area(sx, sy, sw, sh, anchor_x, anchor_y);
    const int scrollbar = Fl::scrollbar_size();
    columns = std::max(1, std::min(columns, (sw - 12 - scrollbar) / (cell_width + 3)));
    const int rows = (static_cast<int>(buttons.size()) + columns - 1) / columns;
    auto* saved = Fl_Group::current();
    GridPopup panel(std::min(sw, columns * (cell_width + 3) + 12 + scrollbar), std::min(sh, rows * 67 + 12), buttons, columns);
    Fl_Group::current(saved);
    panel.color(color());
    panel.viewport->color(color());
    panel.position(std::clamp(anchor_x, sx, std::max(sx, sx + sw - panel.w())),
                   std::clamp(anchor_y, sy, std::max(sy, sy + sh - panel.h())));
    popup_ = &panel;
    const auto restore = [&] {
        auto* focus = Fl::focus();
        const bool return_to_trigger = !focus || panel.contains(focus);
        panel.hide();
        for (const auto& item : items_) strip_->add(*item.widget);
        popup_ = nullptr;
        layout();
        for (const auto& item : items_) if (item.visible && item.widget->value()) { reveal(*item.widget); break; }
        if (return_to_trigger) expander_->take_focus();
        else focus->take_focus();
    };
    try {
        for (std::size_t i = 0; i < buttons.size(); ++i) {
            auto* item = buttons[i];
            panel.viewport->add(*item);
            item->resize(6 + static_cast<int>(i % columns) * (cell_width + 3), 6 + static_cast<int>(i / columns) * 67, cell_width, 64);
        }
        panel.set_modal();
        PopupDispatch dispatch(panel);
        panel.show();
        auto* focus = buttons.front();
        for (auto* item : buttons) if (item->value()) { focus = item; break; }
        focus->take_focus();
        while (panel.shown()) Fl::wait();
    } catch (...) { restore(); throw; }
    restore();
}
} // namespace fltk_ribbon
