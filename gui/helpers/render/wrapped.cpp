#include "wrapped.hpp"

void c_render::init()
{
    ImGuiIO* io = &ImGui::GetIO();
    io->IniFilename = nullptr;
    io->LogFilename = nullptr;

	int rasterizer_pixelizate_flags = ImGuiFreeTypeBuilderFlags_Monochrome | ImGuiFreeTypeBuilderFlags_MonoHinting | ImGuiFreeTypeBuilderFlags_Bitmap; 

    fonts[FONT_MENU_REGULAR] = create_from_system(io, "Tahoma", 11.0f, rasterizer_pixelizate_flags);
}

bool c_render::get_system_font_path(std::string_view font_name, std::string& result) {
    char windows_directory[MAX_PATH];

    if (!GetWindowsDirectoryA(windows_directory, MAX_PATH))
        return false;

    const auto fonts_directory = std::string(windows_directory).append("\\Fonts\\");

    HKEY registry_key;

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts", 0, KEY_READ, &registry_key))
        return false;

    auto index = 0u;

    char value_name[MAX_PATH];
    char value_data[MAX_PATH];

    do {
        auto value_name_size = MAX_PATH;
        auto value_data_size = MAX_PATH;
        auto value_type = 0u;

        const auto error = RegEnumValueA(registry_key, index, value_name, (DWORD*)&value_name_size, nullptr, (DWORD*)&value_type,
            (BYTE*)value_data, (DWORD*)&value_data_size);

        index++;

        if (error == ERROR_NO_MORE_ITEMS) {
            RegCloseKey(registry_key);

            return false;
        }

        if (error || value_type != REG_SZ)
            continue;

        if (_strnicmp(font_name.data(), value_name, font_name.size()) != 0)
            continue;

        result = fonts_directory + std::string(value_data, value_data_size);

        RegCloseKey(registry_key);

        return true;
    } while (true);
}

ImFont* c_render::create_from_system(ImGuiIO* io, std::string_view font_name, float size, int rasterizer_flags, std::initializer_list<ImWchar> glyph_ranges) {
    std::string font_path;

    if (!get_system_font_path(font_name, font_path))
        return nullptr;

    ImFontConfig font_config;

    font_config.FontLoaderFlags = rasterizer_flags;

    return io->Fonts->AddFontFromFileTTF(font_path.data(), size, &font_config, glyph_ranges.size() == 0 ? nullptr : glyph_ranges.begin());
}

ImFont* c_render::create_from_ttf(ImGuiIO* io, const uint8_t* ttf_data, int ttf_data_size, float size, int rasterizer_flags, std::initializer_list<ImWchar> glyph_ranges) {
    ImFontConfig font_config;

    font_config.FontData = std::malloc(ttf_data_size);
    font_config.FontDataSize = ttf_data_size;
    font_config.SizePixels = size;
    font_config.GlyphRanges = glyph_ranges.size() == 0 ? nullptr : glyph_ranges.begin();
    font_config.FontLoaderFlags = rasterizer_flags;

    std::memcpy(font_config.FontData, ttf_data, ttf_data_size);

    return io->Fonts->AddFont(&font_config);
}