#pragma once

enum e_font_names {
	font_name_none = 0,
	font_name_regular = 1,
	font_name_bold = 2,
	font_counter
};

enum e_line_flags {
	line_flag_none = 0,
	line_flag_anti_aliased_lines = 1 << 0, 
	line_flag_anti_aliased_lines_use_texture = 1 << 1,  
	line_flag_anti_aliased_fill = 1 << 2, 
	line_flag_allow_vtx_offset = 1 << 3   
};

enum e_text_flags {
	text_flag_none = 0,
	text_flag_dropshadow = 1 << 0,
	text_flag_outline = 1 << 1,
	text_flag_centered_x = 1 << 2,
	text_flag_centered_y = 1 << 3,
	text_flag_right_align = 1 << 4,
	text_flag_bottom_align = 1 << 5
};

enum e_rect_outline_flags {
	rect_flag_outline_none = 0,
	rect_flag_inner_outline = 1,
	rect_flag_outer_outline = 2,
	rect_flag_all_outline = 3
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

enum e_filled_rect_multicolor_flags {
	rect_multicolor_none = 0,
	rect_multicolor_vertical = 1 << 0,
	rect_multicolor_horizontal = 1 << 1
};

enum e_texture_names {
	texture_logo = 0,
	texture_icons = 1,
	texture_counter
};