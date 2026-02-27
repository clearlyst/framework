#pragma once
#include "../vector/vector.hpp"

enum e_font_names {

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
	text_flag_outline = 2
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

struct draw_object_t {
	draw_object_t(const e_draw_type type, std::any&& obj) : m_type(type), m_obj(std::move(obj)) {}

	e_draw_type m_type = e_draw_type::draw_type_none;
	std::any m_obj = { };
};

struct texture_draw_object_t {
	c_vector_2d m_position = { };
	c_vector_2d m_size = { };
	unsigned int m_color = { };
	void* m_texture_id = { };
	float m_rounding = { };
	int m_draw_flags = { };
};

struct text_draw_object_t {
	ImFont* m_font = { };
	c_vector_2d m_position = { };
	std::string m_text = { };
	unsigned int m_color = { };
	unsigned int m_outline_color = { };
	e_text_flags m_draw_flags = { };
};

struct line_draw_object_t {
	c_vector_2d m_start = { };
	c_vector_2d m_end = { };
	unsigned int m_color = 0x0;
	float m_thickness = 0.f;
};

struct rect_draw_object_t {
	c_vector_2d m_min = { };
	c_vector_2d m_max = { };
	unsigned int m_color = { };
	unsigned int m_outline_color = { };
	bool m_filled = false;
	float m_rounding = 0.f;
	int m_corner_rounding_flags = 0;
	float m_thickness = 1.f;
	unsigned int m_outline_flags = e_rect_flags::rect_flag_none;
};

struct triangle_draw_object_t {
	c_vector_2d m_first = { };
	c_vector_2d m_second = { };
	c_vector_2d m_third = { };
	unsigned int m_color = { };
	unsigned int m_draw_flags = e_triangle_flags::triangle_flag_none;
	unsigned int m_outline_color = { };
	float m_thickness = 0.f;
};

class c_render
{
public:

};