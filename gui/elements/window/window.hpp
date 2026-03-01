#pragma once
#include "globals.hpp"
#include "layout.hpp"
#include "input.hpp"
#include "wrapped.hpp"
#include "style.hpp"

class c_window {
    c_layout main_layout_;

    bool first_run_;
    bool dragging_;
    bool resizing_;

    c_vector_2d pos_;
    c_vector_2d size_;
    c_vector_2d min_size_;

    c_vector_2d interact_mouse_pos_;
    c_vector_2d interact_ref_;

    c_layout_item root_;

    c_render& render_;  
    c_input& input_;    
public:
    c_window(const c_vector_2d& pos, const c_vector_2d& size, c_render& renderer, c_input& input);

    void render();
};