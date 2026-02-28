#pragma once
#include "globals.hpp"
#include "enums.hpp"
#include "objects.hpp"

using draw_command_t = std::variant<text_draw_object_t, line_draw_object_t, rect_draw_object_t, triangle_draw_object_t, circle_draw_object_t>;

class c_render
{
public:
	void init();
	~c_render() = default;
public:
	void draw_cached_data(ImDrawList* draw_list);
public:
	void split_layers(ImDrawList* draw_list, int m_index);
	void set_layer(ImDrawList* draw_list, int m_index);
public:
	void push_clip(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, bool m_intersect);
	void reset_clip(ImDrawList* draw_list);
	void pop_clip(ImDrawList* draw_list);
public:
	float get_frame_time();
	c_vector_2d get_screen_size();
public:
	void submit(text_draw_object_t&& m_object);
	void submit(line_draw_object_t&& m_object);
	void submit(rect_draw_object_t&& m_object);
	void submit(triangle_draw_object_t&& m_object);
	void submit(circle_draw_object_t&& m_object);
private:
	std::array<ImFont*, e_font_names::font_counter> m_fonts;
	std::deque<draw_command_t> m_thread_safe_draw_data;
	std::shared_mutex m_mutex;
private:
	void draw_line(ImDrawList* draw_list, const c_vector_2d& m_start, const c_vector_2d& m_end, const c_color& m_color, float m_thickness);
	void draw_rect(ImDrawList* draw_list, bool m_filled, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, float m_thickness, int m_corner_rounding_flags, int m_outline_flags);
	void draw_triangle(ImDrawList* draw_list, bool m_filled, const c_vector_2d& m_first, const c_vector_2d& m_second, const c_vector_2d& m_third, const c_color& m_color, const c_color& m_outline_color, float m_rounding, float m_thickness, int m_corner_rounding_flags, int m_outline_flags);
	void draw_cirlce(ImDrawList* draw_list, bool m_filled, const c_vector_2d& m_position, const c_color& m_color, const c_color& m_outline_color, float m_radius, float m_thickness, int m_outline_flags);
	void draw_text(ImDrawList* draw_list, int m_font, const c_vector_2d& m_position, const std::string& m_text, const c_color& m_color, const c_color& m_outline_color, int draw_flags);
private:
	c_vector_2d measure_text(int m_font, const std::string& text);
private:
	static bool get_system_font_path(std::string_view font_name, std::string& result);
	static ImFont* create_from_system(ImGuiIO* io, std::string_view font_name, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
	static ImFont* create_from_ttf(ImGuiIO* io, const uint8_t* ttf_data, int ttf_data_size, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
};