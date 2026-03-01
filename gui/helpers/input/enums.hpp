#pragma once

enum e_mouse_button {
    mouse_button_left,
    mouse_button_right,
    mouse_button_middle,
    mouse_button_side_1,
    mouse_button_side_2,
};

enum e_mouse_cursor {
    mouse_cursor_none = -1,
    mouse_cursor_arrow = 0,
    mouse_cursor_text_input,
    mouse_cursor_resize_all,
    mouse_cursor_resize_ns,
    mouse_cursor_resize_ew,
    mouse_cursor_resize_newsw,
    mouse_cursor_resize_nwse,
    mouse_cursor_hand,
    mouse_cursor_not_allowed,
};
