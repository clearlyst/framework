#include "window.hpp"

c_window::c_window(const c_vector_2d& m_position, const c_vector_2d& m_size, c_render& renderer, c_input& input) : render_(renderer), input_(input), pos_(m_position), size_(m_size), min_size_(m_size)
{
    main_layout_.reserve(2048);

    first_run_ = true;
    dragging_ = false;
    resizing_ = false;
}

void c_window::render()
{
    main_layout_.reset();

    root_ = main_layout_.item(0, LAY_ROW | LAY_START).margins(pos_.m_x, pos_.m_y, 0.f, 0.f).size(size_.m_x, size_.m_y);

    main_layout_.run();

    const auto [root_pos, root_size] = main_layout_.rect_to_pos_size(root_.get_rect());

    const auto mouse_pos = input_.get_mouse_pos();
    const auto screen_size = render_.get_screen_size();

    const bool body_hovered = input_.is_in_bounds(root_pos, root_pos.add(root_size));
    const bool resize_hovered = input_.is_in_bounds(root_pos.add(root_size).remove(style::background::resize), root_pos.add(root_size).add(style::background::resize));

    if (!dragging_ && body_hovered && !resize_hovered && input_.is_mouse_clicked(e_mouse_button::mouse_button_left))
    {
        dragging_ = true;
        interact_mouse_pos_ = mouse_pos;
        interact_ref_ = pos_;
    }

    if (dragging_)
    {
        if (input_.is_mouse_down(e_mouse_button::mouse_button_left))
        {
            const auto delta = mouse_pos.remove(interact_mouse_pos_);
            float max_x = std::max(style::background::margin, screen_size.m_x - size_.m_x - style::background::margin);
            float max_y = std::max(style::background::margin, screen_size.m_y - size_.m_y - style::background::margin);

            pos_.m_x = std::clamp(interact_ref_.m_x + delta.m_x, style::background::margin, max_x);
            pos_.m_y = std::clamp(interact_ref_.m_y + delta.m_y, style::background::margin, max_y);
        }
        else
        {
            dragging_ = false;
        }
    }

    if (!resizing_ && resize_hovered && input_.is_mouse_clicked(e_mouse_button::mouse_button_left))
    {
        resizing_ = true;
        interact_mouse_pos_ = mouse_pos;
        interact_ref_ = size_;
    }

    if (resizing_)
    {
        input_.set_cursor(e_mouse_cursor::mouse_cursor_resize_nwse);

        if (input_.is_mouse_down(e_mouse_button::mouse_button_left))
        {
            const auto delta = mouse_pos.remove(interact_mouse_pos_);
            float max_width = std::max(min_size_.m_x, screen_size.m_x - pos_.m_x - style::background::margin);
            float max_height = std::max(min_size_.m_y, screen_size.m_y - pos_.m_y - style::background::margin);

            size_.m_x = std::clamp(interact_ref_.m_x + delta.m_x, min_size_.m_x, max_width);
            size_.m_y = std::clamp(interact_ref_.m_y + delta.m_y, min_size_.m_y, max_height);
        }
        else
        {
            resizing_ = false;
        }
    }

    render_.draw_element(rect_filled_draw_object_t{root_pos, root_size,
        { style::background::color[0], style::background::color[1], style::background::color[2], style::background::color[3]},
        { style::background::outline_color[0], style::background::outline_color[1], style::background::outline_color[2], style::background::outline_color[3]},
         style::background::rounding, style::background::flags, style::background::outline});
}