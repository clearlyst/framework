#pragma once
#include "../vector/vector.hpp"
#include "../colors/colors.hpp"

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

struct polyline_draw_object_t {
	c_vector_2d* m_position = {};
	unsigned long long m_points = {};
	c_color m_color = {};
	unsigned int m_anti_aliasing_flags = {};
	float m_thickness = {};
};

struct rect_draw_object_t {
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_rounding = {};
	float m_thickness = {};
	unsigned int m_corner_rounding_flags = {};
	unsigned int m_outline_flags = {};
};

struct rect_filled_draw_object_t {
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_rounding = {};
	unsigned int m_draw_flags = {};
	bool m_outline = {};
};

struct multi_rect_filled_draw_object_t {
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_start_color = {};
	c_color m_end_color = {};
	c_color m_outline_color = {};
	unsigned int m_draw_flags = {};
	bool m_outline = {};
};

struct triangle_draw_object_t {
	c_vector_2d m_first = {};
	c_vector_2d m_second = {};
	c_vector_2d m_third = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_thickness = {};
	bool m_outline = {};
};

struct triangle_filled_draw_object_t {
	c_vector_2d m_first = {};
	c_vector_2d m_second = {};
	c_vector_2d m_third = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	bool m_outline = {};
};

struct circle_draw_object_t {
	c_vector_2d m_position = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_radius = {};
	float m_thickness = {};
	unsigned int m_number_segments = {};
	bool m_outline = {};
};

struct circle_filled_draw_object_t {
	c_vector_2d m_position = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_radius = {};
	unsigned int m_number_segments = {};
	bool m_outline = {};
};

struct texture_draw_object_t {
	unsigned int m_texture = {};
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_rounding = {};
	bool m_outline = {};
};

struct texture_rounded_draw_object_t {
	unsigned int m_texture = {};
	c_vector_2d m_position = {};
	c_vector_2d m_size = {};
	c_color m_color = {};
	c_color m_outline_color = {};
	float m_rounding = {};
	unsigned int m_draw_flags = {};
	unsigned int m_corner_rounding_flags = {};
	bool m_outline = {};
};