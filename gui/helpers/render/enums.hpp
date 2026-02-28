#pragma once

enum e_font_names {
	font_name_none = 0,
	font_name_regular = 1,
	font_name_bold = 2,
	font_counter
};

enum e_draw_type {
	draw_type_none = 0,
	draw_type_text = 1,
	draw_type_line = 2,
	draw_type_rect = 3,
	draw_type_triangle = 4,
	draw_type_texture
};

enum e_text_flags {
	text_flag_none = 0,
	text_flag_dropshadow = 1,
	text_flag_outline = 2,
	text_flag_centered_x = 3,
	text_flag_centered_y = 4,
	text_flag_right_align = 5,
	text_flag_bottom_align 
};

enum e_rect_outline_flags {
	rect_flag_outline_none = 0,
	rect_flag_inner_outline = 1,
	rect_flag_outer_outline = 2,
	rect_flag_all_outline
};

enum e_rect_round_flags {
	rect_flag_round_none = 0,
	rect_flag_round_corners_top_left = 1 << 4,
	rect_flag_round_corners_top_right = 1 << 5,
	rect_flag_round_corners_bottom_left = 1 << 6,
	rect_flag_round_corners_bottom_right = 1 << 7,
	rect_flag_round_corners_top = rect_flag_round_corners_top_left | rect_flag_round_corners_top_right,
	rect_flag_round_corners_bottom = rect_flag_round_corners_bottom_left | rect_flag_round_corners_bottom_right,
	rect_flag_round_corners_left = rect_flag_round_corners_top_left | rect_flag_round_corners_bottom_left,
	rect_flag_round_corners_right = rect_flag_round_corners_top_right | rect_flag_round_corners_bottom_right,
	rect_flag_round_corners_all = rect_flag_round_corners_top | rect_flag_round_corners_bottom
};