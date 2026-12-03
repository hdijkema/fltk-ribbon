// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <FL/Fl_Image.H>

namespace fltk_ribbon {
// Native activation is retained, while drawing deliberately has no raised button.
GalleryItem::GalleryItem(int x, int y, int width, int height, const char* caption)
    : Fl_Button(x, y, width, height) {
    copy_label(caption);
    type(FL_RADIO_BUTTON);
    when(FL_WHEN_RELEASE | FL_WHEN_NOT_CHANGED);
    box(FL_FLAT_BOX);
}

// Copy before publishing so temporary captions/samples and invalid input are safe.
void GalleryItem::preview(const char* text, Fl_Font font, int size) {
    if (size < 1 || size > 96) throw std::invalid_argument("Gallery preview size must be 1..96");
    std::string sample = text ? text : "";
    sample_ = std::move(sample);
    sample_font_ = font;
    sample_size_ = size;
    redraw();
}
void GalleryItem::context_menu(std::function<bool(GalleryItem&)> callback) { context_ = std::move(callback); }
void GalleryItem::list_row(bool value) { list_row_ = value; redraw(); }

// Track only painting state; native FLTK retains activation, focus and shortcuts.
int GalleryItem::handle(int event) {
    if (context_press_ && (event == FL_DRAG || event == FL_RELEASE)) {
        if (event == FL_RELEASE) context_press_ = false;
        return 1;
    }
    if (event == FL_PUSH) context_press_ = false;
    if (active_r() && context_ && ((event == FL_PUSH && Fl::event_button() == FL_RIGHT_MOUSE) ||
        (event == FL_KEYDOWN && (Fl::event_key() == FL_Menu || (Fl::event_key() == FL_F+10 && Fl::event_state(FL_SHIFT)))))) {
        Fl_Widget_Tracker alive(this);
        context_press_ = event == FL_PUSH;
        const auto callback = context_;
        const bool chosen = callback(*this);
        if (alive.exists() && chosen && gallery_) gallery_->dismiss();
        return 1;
    }
    if (event == FL_PUSH) { before_press_ = value(); pressing_ = true; }
    if ((event == FL_HIDE || event == FL_DEACTIVATE) && pressing_) { value(before_press_); pressing_ = false; }
    if (event == FL_RELEASE && pressing_) {
        pressing_ = false;
        if (!Fl::event_inside(this)) { value(before_press_); return 1; }
    }
    if (event == FL_ENTER) { hovered_ = true; redraw(); }
    if (event == FL_LEAVE || event == FL_HIDE || event == FL_DEACTIVATE) { hovered_ = false; redraw(); }
    const bool activate = active_r() && ((event == FL_RELEASE && Fl::event_inside(this)) ||
        (event == FL_KEYDOWN && (Fl::event_key() == ' ' || Fl::event_key() == FL_Enter)));
    Fl_Widget_Tracker tracker(this);
    int handled;
    if (event == FL_KEYDOWN && Fl::event_key() == FL_Enter && active_r()) {
        setonly();
        do_callback();
        handled = 1;
    } else handled = Fl_Button::handle(event);
    if (tracker.exists() && activate && handled && gallery_) gallery_->dismiss();
    return event == FL_ENTER || event == FL_LEAVE ? 1 : handled;
}

// Sample typography and the small caption are independent. All ink is clipped;
// theme colors remain ordinary FLTK properties and never affect document layout.
void GalleryItem::draw() {
    const bool focused = Fl::focus() == this;
    const bool outlined = value() || hovered_ || focused;
    Fl_Color background = color();
    if (outlined && active_r()) background = fl_color_average(selection_color(), color(), value() ? .3f : .12f);
    fl_push_clip(x(), y(), w(), h());
    fl_color(background);
    fl_rectf(x(), y(), w(), h());
    if (outlined) {
        fl_color(fl_color_average(labelcolor(), selection_color(), .45f));
        fl_rect(x(), y(), w(), h());
    }
    fl_color(active_r() ? labelcolor() : fl_inactive(labelcolor()));
    if (list_row_) {
        fl_push_clip(x()+4,y()+2,std::max(0,w()-8),std::max(0,h()-4));
        if (image()) image()->draw(x()+4,y()+(h()-image()->h())/2);
        else {
            fl_font(sample_font_,sample_size_);
            if (label()) fl_draw(label(),x()+8,y(),std::max(0,w()-16),h(),FL_ALIGN_LEFT|FL_ALIGN_INSIDE);
        }
        fl_pop_clip(); fl_pop_clip(); return;
    }
    const int caption_height = std::min(18, h());
    const int sample_height = std::max(0, h() - caption_height - 4);
    fl_font(sample_font_, sample_size_);
    fl_push_clip(x() + 5, y() + 2, std::max(0, w() - 10), sample_height);
    fl_draw(sample_.c_str(), x() + 5, y() + 2, std::max(0, w() - 10), sample_height, FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    fl_pop_clip();
    fl_font(labelfont(), labelsize());
    if (label()) fl_draw(label(), x() + 4, y() + h() - caption_height, std::max(0, w() - 8), caption_height, FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    if (focused) draw_focus(FL_BORDER_BOX, x() + 2, y() + 2, std::max(0, w() - 4), std::max(0, h() - 4));
    fl_pop_clip();
}
} // namespace fltk_ribbon
