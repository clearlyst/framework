#include "ui.hpp"

void c_ui::init()
{
    renderer_.init();

    main_window_ = std::make_unique<c_window>(c_vector_2d{ 64.f, 64.f }, c_vector_2d{ 600, 500.f }, renderer_, input_);
}

void c_ui::frame()
{
    if (input_.is_key_pressed(ImGuiKey_Insert))
        is_menu_active ^= true;

    input_.set_can_change_cursor(is_menu_active);

    if (!is_menu_active)
        return;

    main_window_->render();
}

c_render& c_ui::is_render()
{
    return renderer_;
}