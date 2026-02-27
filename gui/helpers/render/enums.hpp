#pragma once

enum e_font_names {
	FONT_MENU_REGULAR,
	FONT_MENU_BOLD,
	FONT_MAX
};

enum e_draw_type {
	draw_type_none = 0,
	draw_type_text = 1,
	draw_type_line = 2,
	draw_type_rect = 3,
	draw_type_triangle = 4,
	draw_type_texture = 5,
	draw_type_max
};

enum e_text_flags {
	text_flag_none = 0,
	text_flag_dropshadow = 1,
	text_flag_outline = 2,
	text_flag_centered_x = 3,
	text_flag_centered_y = 4,
	text_flag_right_align = 5,
	text_flag_bottom_align = 6
};

enum e_rect_flags {
	rect_flag_none = 0,
	rect_flag_inner_outline = 1,
	rect_flag_outer_outline = 2
};

enum e_triangle_flags {
	triangle_flag_none = 0,
	triangle_flag_outline = 1,
	triangle_flag_filled = 2
};