#include "input.hpp"

void c_input::set_cursor(int cursor) {
    ImGui::SetMouseCursor(cursor);
}

void c_input::set_can_change_cursor(bool state) {
    auto& io = ImGui::GetIO();

    if (state) 
        io.ConfigFlags &= ~ImGuiConfigFlags_NoMouseCursorChange;
    else
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
}

float c_input::get_mouse_wheel() {
    const auto& io = ImGui::GetIO();

    return io.MouseWheel;
}

c_vector_2d c_input::get_mouse_pos() {
    const auto& io = ImGui::GetIO();

    return { io.MousePos.x, io.MousePos.y };
}

c_vector_2d c_input::get_mouse_delta() {
    const auto& io = ImGui::GetIO();

    return { io.MouseDelta.x, io.MouseDelta.y };
}

bool c_input::is_in_bounds(const c_vector_2d& min, const c_vector_2d& max) {
    const auto& io = ImGui::GetIO();

    return io.MousePos.x >= min.m_x && io.MousePos.y >= min.m_y && io.MousePos.x <= max.m_x && io.MousePos.y <= max.m_y;
}

bool c_input::is_mouse_clicked(int key, bool repeat) {
    return ImGui::IsMouseClicked(key, repeat);
}

bool c_input::is_mouse_double_clicked(int key) {
    return ImGui::IsMouseDoubleClicked(key);
}

bool c_input::is_mouse_down(int key) {
    return ImGui::IsMouseDown(key);
}

bool c_input::is_mouse_released(int key) {
    return ImGui::IsMouseReleased(key);
}

bool c_input::is_key_pressed(int key, bool repeat) {
    if (key > 0x06)
        return ImGui::IsKeyPressed(static_cast<ImGuiKey>(key), repeat);

    switch (key) {
        case VK_LBUTTON: return is_mouse_clicked(e_mouse_button::mouse_button_left, repeat);
        case VK_MBUTTON: return is_mouse_clicked(e_mouse_button::mouse_button_middle, repeat);
        case VK_RBUTTON: return is_mouse_clicked(e_mouse_button::mouse_button_right, repeat);
        case VK_XBUTTON1: return is_mouse_clicked(e_mouse_button::mouse_button_side_1);
        case VK_XBUTTON2: return is_mouse_clicked(e_mouse_button::mouse_button_side_2);
    }

    return false;
}

bool c_input::is_key_down(int key) {
    if (key > 0x06)
        return ImGui::IsKeyDown(static_cast<ImGuiKey>(key));

    switch (key) {
        case VK_LBUTTON: return is_mouse_down(e_mouse_button::mouse_button_left);
        case VK_MBUTTON: return is_mouse_down(e_mouse_button::mouse_button_middle);
        case VK_RBUTTON: return is_mouse_down(e_mouse_button::mouse_button_right);
        case VK_XBUTTON1: return is_mouse_down(e_mouse_button::mouse_button_side_1);
        case VK_XBUTTON2: return is_mouse_down(e_mouse_button::mouse_button_side_2);
    }

    return false;
}

bool c_input::is_key_released(int key) {
    if (key > 0x06)
        return ImGui::IsKeyReleased(static_cast<ImGuiKey>(key));

    switch (key) {
        case VK_LBUTTON: return is_mouse_released(e_mouse_button::mouse_button_left);
        case VK_MBUTTON: return is_mouse_released(e_mouse_button::mouse_button_middle);
        case VK_RBUTTON: return is_mouse_released(e_mouse_button::mouse_button_right);
        case VK_XBUTTON1: return is_mouse_released(e_mouse_button::mouse_button_side_1);
        case VK_XBUTTON2: return is_mouse_released(e_mouse_button::mouse_button_side_2);
    }

    return false;
}

float c_input::get_key_press_length(int key) {
    return ImGui::GetKeyData(static_cast<ImGuiKey>(key))->DownDuration;
}

float c_input::get_mouse_click_length(int key) {
    const auto& io = ImGui::GetIO();

    return io.MouseDownDuration[key];
}