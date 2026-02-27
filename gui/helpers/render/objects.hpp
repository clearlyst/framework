#pragma once
#include "../vector/vector.hpp"
#include "../colors/colors.hpp"

struct draw_object_t {
	draw_object_t(const unsigned int type, std::any&& obj) : m_type(type), m_obj(std::move(obj)) {}

	unsigned int m_type = {};
	std::any m_obj = {};
};

struct texture_draw_object_t {
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_color = {};
	void* m_texture_id = {};
	float m_rounding = {};
	unsigned int m_draw_flags = {};
};

struct text_draw_object_t {
	c_vector_2d m_position = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	ImFont* m_font = {};
	std::string m_text = {};
	unsigned int m_draw_flags = {};
};

struct line_draw_object_t {
	c_vector_2d m_start = {};
	c_vector_2d m_end = {};
	c_color m_color = {};
	float m_thickness = {};
};

struct rect_draw_object_t {
	c_vector_2d m_min = {};
	c_vector_2d m_max = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	bool m_filled = {};
	float m_rounding = {};
	float m_thickness = {};
	unsigned int m_corner_rounding_flags = {};
	unsigned int m_outline_flags = {};
};

struct triangle_draw_object_t {
	c_vector_2d m_first = {};
	c_vector_2d m_second = {};
	c_vector_2d m_third = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	bool m_filled = {};
	float m_rounding = {};
	float m_thickness = {};
	unsigned int m_corner_rounding_flags = {};
	unsigned int m_outline_flags = {};
};
