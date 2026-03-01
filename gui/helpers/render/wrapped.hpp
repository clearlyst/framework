#pragma once
#include "globals.hpp"
#include "enums.hpp"
#include "objects.hpp"

using draw_command_t = std::variant<
	text_draw_object_t,
	line_draw_object_t,
	polyline_draw_object_t,
	rect_draw_object_t,
	rect_filled_draw_object_t,
	multi_rect_filled_draw_object_t,
	triangle_draw_object_t,
	triangle_filled_draw_object_t,
	circle_draw_object_t,
	circle_filled_draw_object_t,
	texture_draw_object_t,
	texture_rounded_draw_object_t
>;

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
	void draw_element(draw_command_t&& m_object);
public:
	float get_frame_time();
	c_vector_2d get_screen_size();
private:
	std::array<ImFont*, e_font_names::font_counter> m_fonts;
	std::array<ID3D11Texture3D*, e_texture_names::texture_counter> m_textures;
	std::deque<draw_command_t> m_thread_safe_draw_data;
	std::shared_mutex m_mutex;
private:
	void draw_line(ImDrawList* draw_list, const c_vector_2d& m_start, const c_vector_2d& m_end, const c_color& m_color, float m_thickness);
	void draw_polyline(ImDrawList* draw_list, const c_vector_2d* m_position, long long m_points, const c_color& m_color, int m_anti_aliasing_flags, float m_thickness);
	void draw_rect(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, float m_thickness, int m_corner_rounding_flags, int m_draw_flags);
	void draw_filled_rect(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, int m_draw_flags, bool m_outline);
	void draw_filled_rect_multicolor(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_start_color, const c_color& m_end_color, const c_color& m_outline_color, int m_draw_flags, bool m_outline);
	void draw_triangle(ImDrawList* draw_list, const c_vector_2d& m_first, const c_vector_2d& m_second, const c_vector_2d& m_third, const c_color& m_color, const c_color& m_outline_color, float m_thickness, bool m_outline);
	void draw_filled_triangle(ImDrawList* draw_list, const c_vector_2d& m_first, const c_vector_2d& m_second, const c_vector_2d& m_third, const c_color& m_color, const c_color& m_outline_color, bool m_outline);
	void draw_circle(ImDrawList* draw_list, const c_vector_2d& m_position, const c_color& m_color, const c_color& m_outline_color, float m_radius, float m_thickness, int m_number_segments, bool m_outline);
	void draw_filled_circle(ImDrawList* draw_list, const c_vector_2d& m_position, const c_color& m_color, const c_color& m_outline_color, float m_radius, int m_number_segments, bool m_outline);
	void draw_text(ImDrawList* draw_list, int m_font, const c_vector_2d& m_position, const std::string& m_text, const c_color& m_color, const c_color& m_outline_color, int m_draw_flags);
	void draw_image(ImDrawList* draw_list, int m_texture, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, bool m_outline);
	void draw_image_rounded(ImDrawList* draw_list, int m_texture, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, int m_corner_rounding_flags, bool m_outline);
private:
	c_vector_2d measure_text(int m_font, const std::string& text);
private:
	static bool get_system_font_path(std::string_view font_name, std::string& result);
	static ImFont* create_from_system(ImGuiIO* io, std::string_view font_name, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
	static ImFont* create_from_ttf(ImGuiIO* io, const uint8_t* ttf_data, int ttf_data_size, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
	static ID3D11ShaderResourceView* create_from_png(ID3D11Device* device, uint8_t* png_data, int png_data_size);
};