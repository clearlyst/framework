#pragma once
#include "globals.hpp"
#include "enums.hpp"
#include "objects.hpp"

inline static std::array<ImFont*, e_font_names::FONT_MAX> fonts;

class c_render
{
public:
	void init();
private:
	static bool get_system_font_path(std::string_view font_name, std::string& result);
	static ImFont* create_from_system(ImGuiIO* io, std::string_view font_name, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
	static ImFont* create_from_ttf(ImGuiIO* io, const uint8_t* ttf_data, int ttf_data_size, float size, int rasterizer_flags = 0, std::initializer_list<ImWchar> glyph_ranges = {});
};