#pragma once
#include "../vector/vector.hpp"
#include "../colors/colors.hpp"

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
	unsigned int m_font = {};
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
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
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

struct circle_draw_object_t {
	c_vector_2d m_position = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	bool m_filled = {};
	float m_radius = {};
	float m_thickness = {};
	unsigned int m_segments = {};
	unsigned int m_outline_flags = {};
};

