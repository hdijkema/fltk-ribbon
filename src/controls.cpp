// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_ribbon/ribbon.h>
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>

namespace fltk_ribbon {
DialogLauncher::DialogLauncher(int x,int y,int width,int height,const char* label)
    : Fl_Button(x,y,width,height) { box(FL_FLAT_BOX); if (label) copy_tooltip(label); }

// Keep native keyboard/press semantics, with a quiet caption-corner affordance.
int DialogLauncher::handle(int event) {
    if (event == FL_ENTER) { hovered_ = true; redraw(); }
    if (event == FL_LEAVE || event == FL_HIDE || event == FL_DEACTIVATE) { hovered_ = false; redraw(); }
    const int handled = Fl_Button::handle(event);
    return event == FL_ENTER || event == FL_LEAVE ? 1 : handled;
}

// A compact corner-and-diagonal mark identifies further settings independently
// of label fonts/SVG loaders. Native/CSS boxes retain the host's active theme.
void DialogLauncher::draw() {
    Fl_Button::draw();
    const bool hot = hovered_ || value() || Fl::focus() == this;
    if (box() == FL_FLAT_BOX && hot && active_r()) {
        fl_color(fl_color_average(selection_color(),color(),.15f)); fl_rectf(x(),y(),w(),h());
        fl_color(fl_color_average(labelcolor(),color(),.35f)); fl_rect(x(),y(),w(),h());
    }
    fl_push_clip(x(),y(),w(),h());
    fl_color(active_r() ? labelcolor() : fl_inactive(labelcolor()));
    const int cx = x()+w()/2, cy = y()+h()/2;
    fl_line(cx-4,cy+3,cx-4,cy-4,cx+3,cy-4);
    fl_line(cx-2,cy-2,cx+4,cy+4);
    fl_line(cx,cy+4,cx+4,cy+4,cx+4,cy);
    if (Fl::focus() == this) draw_focus();
    fl_pop_clip();
}
namespace {
// Native button behavior with a clear drawn indicator, independent of label fonts.
class GalleryArrow : public Fl_Button {
public:
    explicit GalleryArrow(int direction) : Fl_Button(0, 0, 1, 1), direction_(direction) {}
protected:
    void draw() override {
        Fl_Button::draw();
        fl_color(active_r() ? labelcolor() : fl_inactive(labelcolor()));
        const int mx = x() + w() / 2, my = y() + h() / 2;
        if (direction_ == 0) fl_polygon(mx - 3, my + 2, mx + 3, my + 2, mx, my - 2);
        else fl_polygon(mx - 3, my - 2, mx + 3, my - 2, mx, my + 2);
        if (direction_ == 2) fl_line(mx - 3, my + 5, mx + 3, my + 5);
    }
private:
    int direction_;
};
}
// The fixed band divides into equal rows; host controls retain native sizing.
Column::Column(int x, int y, int width, int rows) : Fl_Group(x, y, width, 64), rows_(rows) {
    if (rows < 1 || rows > 3) throw std::invalid_argument("Ribbon column needs 1..3 rows");
    resizable(nullptr);
    end();
}

// Validate capacity before parenting so a failed insertion keeps its old owner.
void Column::add_control(Fl_Widget& control, int rows) {
    if (control.contains(this) || rows < 1 || rows > rows_ - used_)
        throw std::invalid_argument("Ribbon column needs 1..3 available rows");
    Fl_Group::add(control);
    const int step = 66 / rows_;
    control.resize(x(), y() + used_ * step, w(), rows * step - 2);
    used_ += rows;
    init_sizes();
}

// Keep the host button itself so shortcuts, SVG ownership and toggles survive.
SplitButton::SplitButton(Fl_Button& action, bool large)
    : SplitButton(action,*new Fl_Menu_Button(0,0,1,1),large) {
    menu_->tooltip("More options");
}

// Adopt the actual host-styled menu; never clone or forward its callback.
SplitButton::SplitButton(Fl_Button& action,Fl_Menu_Button& menu,bool large)
    : Fl_Group(0,0,1,1),action_(&action),menu_(&menu),large_(large) {
    add(action); add(menu);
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
        if(!menu_->active_r()) return 0;
        if (menu_->handle(event)) return 1;
        menu_->popup();
        return 1;
    }
    return Fl_Group::handle(event);
}

// Keep the expander outside the scrolling strip, so it remains visible on overflow.
Gallery::Gallery(int x, int y, int width, int height) : Fl_Group(x, y, width, height) {
    resizable(nullptr);
    box(FL_FLAT_BOX);
    strip_ = new Fl_Scroll(x, y, std::max(1, width - 22), height);
    strip_->type(0); // Native clipping/scroll_to, with gallery arrows instead of bars.
    strip_->box(FL_FLAT_BOX);
    strip_->end();
    previous_ = new GalleryArrow(0);
    previous_->tooltip("Previous gallery items");
    previous_->callback([](Fl_Widget*, void* context) {
        auto& gallery = *static_cast<Gallery*>(context);
        gallery.strip_->scroll_to(std::max(0, gallery.xposition() - gallery.strip_->w()), 0);
        gallery.layout();
    }, this);
    next_ = new GalleryArrow(1);
    next_->tooltip("Next gallery items");
    next_->callback([](Fl_Widget*, void* context) {
        auto& gallery = *static_cast<Gallery*>(context);
        gallery.strip_->scroll_to(gallery.xposition() + gallery.strip_->w(), 0);
        gallery.layout();
    }, this);
    expander_ = new GalleryArrow(2);
    expander_->tooltip("More gallery items");
    expander_->callback([](Fl_Widget*, void* context) { static_cast<Gallery*>(context)->popup(); }, this);
    end();
    resize(x, y, width, height);
}

// Preserve each authored item width separately from temporary popup-grid geometry.
void Gallery::add_item(Fl_Button& item, int width) {
    if (width < 32 || width > 512 || item.contains(this) || strip_->contains(&item))
        throw std::invalid_argument("Invalid ribbon gallery item");
    items_.push_back({&item, width});
    strip_->add(item);
    if (auto* preview = dynamic_cast<GalleryItem*>(&item)) preview->gallery_ = this;
    layout();
}

// Keep hidden entries registered so reopening preserves object identity/callbacks.
void Gallery::visible(Fl_Button& item,bool value) {
    auto found = std::find_if(items_.begin(),items_.end(),[&](const Item& entry) { return entry.widget == &item; });
    if (found == items_.end()) throw std::invalid_argument("Item does not belong to this gallery");
    found->visible = value;
    if (popup_) { popup_->hide(); return; }
    layout();
}
bool Gallery::visible(const Fl_Button& item) const {
    const auto found = std::find_if(items_.begin(),items_.end(),[&](const Item& entry) { return entry.widget == &item; });
    if (found == items_.end()) throw std::invalid_argument("Item does not belong to this gallery");
    return found->visible;
}

// Popup items have a different owner
// and must not move when a host status/theme refresh lays out the original ribbon.
void Gallery::layout() {
    for (auto* arrow : {previous_, next_, expander_}) { arrow->color(color()); arrow->labelcolor(labelcolor()); }
    if (popup_) return;
    int total = 4;
    for (const auto& item : items_) if (item.visible) total += item.width + 3;
    const int offset = std::clamp(strip_->xposition(), 0, std::max(0, total - strip_->w()));
    strip_->scroll_to(offset, 0);
    int left = strip_->x() + 3 - offset;
    for (const auto& item : items_) {
        if (!item.visible) { item.widget->hide(); continue; }
        item.widget->show();
        item.widget->resize(left, strip_->y() + 3, item.width, std::max(1, strip_->h() - 6));
        left += item.width + 3;
    }
    if (offset > 0) previous_->activate(); else previous_->deactivate();
    if (offset < total - strip_->w()) next_->activate(); else next_->deactivate();
    strip_->redraw();
}

void Gallery::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height);
    strip_->resize(x, y, std::max(1, width - 22), height);
    const int step = height / 3;
    previous_->resize(x + width - 20, y, 20, step);
    next_->resize(x + width - 20, y + step, 20, step);
    expander_->resize(x + width - 20, y + step * 2, 20, height - step * 2);
    layout();
}

// Host selection and native focus share one reveal path, with no synthetic action.
void Gallery::reveal(const Fl_Widget& item) {
    const auto found = std::find_if(items_.begin(), items_.end(), [&](const Item& entry) { return entry.widget == &item; });
    if (found == items_.end()) throw std::invalid_argument("Item does not belong to this gallery");
    if (!found->visible) return;
    if (popup_) return;
    int offset = strip_->xposition();
    if (item.x() < strip_->x() + 3) offset -= strip_->x() + 3 - item.x();
    else if (item.x() + item.w() > strip_->x() + strip_->w() - 3) offset += item.x() + item.w() - strip_->x() - strip_->w() + 3;
    if (offset != strip_->xposition()) { strip_->scroll_to(std::max(0, offset), 0); layout(); }
}

// Native Tab traversal remains authoritative; only focused item visibility is new.
int Gallery::handle(int event) {
    const int handled = Fl_Group::handle(event);
    for (const auto& item : items_) if (item.widget == Fl::focus()) { reveal(*item.widget); break; }
    return handled;
}
} // namespace fltk_ribbon
