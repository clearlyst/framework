#pragma once
#include "../gui/elements/window/window.hpp"

class c_ui {
private:
    c_render renderer_;  
    c_input  input_;     

    std::unique_ptr<c_window> main_window_;

    bool is_menu_active = true;

public:
    void init();
    void frame();
    c_render& is_render();
};