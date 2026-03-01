#include "wrapped.hpp"

void c_render::init()
{
    auto& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;

	int rasterizer_flags = ImGuiFreeTypeBuilderFlags_ForceAutoHint | ImGuiFreeTypeBuilderFlags_Bitmap;

    m_fonts[e_font_names::font_name_regular] = create_from_system(&io, "Tahoma", 16.0f, rasterizer_flags);
    m_fonts[e_font_names::font_name_bold] = create_from_system(&io, "Verdana Bold", 16.0f, rasterizer_flags);
}

void c_render::draw_cached_data(ImDrawList* draw_list)
{
    std::deque<draw_command_t> local_copy;

    {
        std::unique_lock lock(m_mutex);
        if (m_thread_safe_draw_data.empty())
            return;

        local_copy.swap(m_thread_safe_draw_data);
    }

    for (auto& cmd : local_copy)
    {
        std::visit([&](auto& obj)
        {
            using T = std::decay_t<decltype(obj)>;

            if constexpr (std::is_same_v<T, text_draw_object_t>)
            {
                draw_text(draw_list, obj.m_font, obj.m_position, obj.m_text, obj.m_color, obj.m_outline_color, obj.m_draw_flags);
            }
            else if constexpr (std::is_same_v<T, line_draw_object_t>)
            {
               draw_line(draw_list, obj.m_start, obj.m_end, obj.m_color, obj.m_thickness);
            }
            else if constexpr (std::is_same_v<T, polyline_draw_object_t>)
            {
                draw_polyline(draw_list, obj.m_position, obj.m_points, obj.m_color, obj.m_anti_aliasing_flags, obj.m_thickness);
            }
            else if constexpr (std::is_same_v<T, rect_draw_object_t>)
            {
                draw_rect(draw_list, obj.m_position, obj.m_size, obj.m_color, obj.m_outline_color, obj.m_rounding, obj.m_thickness, obj.m_corner_rounding_flags, obj.m_outline_flags);
            }
            else if constexpr (std::is_same_v<T, rect_filled_draw_object_t>)
            {
                draw_filled_rect(draw_list, obj.m_position, obj.m_size, obj.m_color, obj.m_outline_color, obj.m_rounding, obj.m_draw_flags, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, multi_rect_filled_draw_object_t>)
            {
                draw_filled_rect_multicolor(draw_list, obj.m_position, obj.m_size, obj.m_start_color, obj.m_end_color, obj.m_outline_color, obj.m_draw_flags, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, triangle_draw_object_t>)
            {
                draw_triangle(draw_list, obj.m_first, obj.m_second, obj.m_third, obj.m_color, obj.m_outline_color, obj.m_thickness, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, triangle_filled_draw_object_t>)
            {
                draw_filled_triangle(draw_list, obj.m_first, obj.m_second, obj.m_third, obj.m_color, obj.m_outline_color, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, circle_draw_object_t>)
            {
                draw_circle(draw_list, obj.m_position, obj.m_color, obj.m_outline_color, obj.m_radius, obj.m_thickness, obj.m_number_segments, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, circle_filled_draw_object_t>)
            {
                draw_filled_circle(draw_list, obj.m_position, obj.m_color, obj.m_outline_color, obj.m_radius, obj.m_number_segments, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, texture_draw_object_t>)
            {
                draw_image(draw_list, obj.m_texture, obj.m_position, obj.m_size, obj.m_color, obj.m_outline_color, obj.m_outline);
            }
            else if constexpr (std::is_same_v<T, texture_rounded_draw_object_t>)
            {
                draw_image_rounded(draw_list, obj.m_texture, obj.m_position, obj.m_size, obj.m_color, obj.m_outline_color, obj.m_rounding, obj.m_corner_rounding_flags, obj.m_outline);
            }
        }, cmd);
    }
}

void c_render::split_layers(ImDrawList* draw_list, int m_index) {
    draw_list->ChannelsSplit(m_index);
}

void c_render::set_layer(ImDrawList* draw_list, int m_index) {
    draw_list->ChannelsSetCurrent(m_index);
}

void c_render::push_clip(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, bool m_intersect) {
    draw_list->PushClipRect(m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), m_intersect);
}

void c_render::reset_clip(ImDrawList* draw_list) {
    draw_list->PushClipRectFullScreen();
}

void c_render::pop_clip(ImDrawList* draw_list) {
    draw_list->PopClipRect();
}

void c_render::draw_element(draw_command_t&& m_object)
{
    std::unique_lock lock(m_mutex);
    m_thread_safe_draw_data.emplace_back(std::move(m_object));
}

void c_render::draw_line(ImDrawList* draw_list, const c_vector_2d& m_start, const c_vector_2d& m_end, const c_color& m_color, float m_thickness)
{
    draw_list->AddLine(m_start.to_ImVec2(), m_end.to_ImVec2(), m_color.to_u32(), m_thickness);
}

void c_render::draw_polyline(ImDrawList* draw_list, const c_vector_2d* m_position, long long m_points, const c_color& m_color, int m_anti_aliasing_flags, float m_thickness)
{
    draw_list->AddPolyline((ImVec2*)(m_position), m_points, m_color.to_u32(), m_anti_aliasing_flags, m_thickness);
}

void c_render::draw_rect(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, float m_thickness, int m_corner_rounding_flags, int m_draw_flags)
{
    draw_list->AddRect(m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), m_color.to_u32(), m_rounding, m_draw_flags);

    if (m_draw_flags & e_rect_outline_flags::rect_flag_all_outline)
    {
        draw_list->AddRect(m_position.add(1.f).to_ImVec2(), m_position.add(m_size).remove(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_corner_rounding_flags, 1.0f);
        draw_list->AddRect(m_position.remove(1.f).to_ImVec2(), m_position.add(m_size).add(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_corner_rounding_flags, 1.0f);
    }
    else if (m_draw_flags & e_rect_outline_flags::rect_flag_inner_outline)
        draw_list->AddRect(m_position.add(1.f).to_ImVec2(), m_position.add(m_size).remove(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_corner_rounding_flags, 1.0f);
    else if (m_draw_flags & e_rect_outline_flags::rect_flag_outer_outline)
        draw_list->AddRect(m_position.remove(1.f).to_ImVec2(), m_position.add(m_size).add(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_corner_rounding_flags, 1.0f);
}

void c_render::draw_filled_rect(ImDrawList* draw_list,const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, int m_draw_flags, bool m_outline)
{
    draw_list->AddRectFilled(m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), m_color.to_u32(), m_rounding, m_draw_flags);
    
    if (m_outline)
        draw_list->AddRect(m_position.remove(1.f).to_ImVec2(), m_position.add(m_size).add(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_draw_flags, 1.0f);
}

void c_render::draw_filled_rect_multicolor(ImDrawList* draw_list, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_start_color, const c_color& m_end_color, const c_color& m_outline_color, int m_draw_flags, bool m_outline)
{
    if (m_draw_flags & e_filled_rect_multicolor_flags::rect_multicolor_vertical)
        draw_list->AddRectFilledMultiColor(m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), m_start_color.to_u32(), m_end_color.to_u32(), m_end_color.to_u32(), m_start_color.to_u32());
    else if (m_draw_flags & e_filled_rect_multicolor_flags::rect_multicolor_horizontal)
        draw_list->AddRectFilledMultiColor(m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), m_start_color.to_u32(), m_start_color.to_u32(), m_end_color.to_u32(), m_end_color.to_u32());

    if (m_outline)
        draw_list->AddRect(m_position.add(1.f).to_ImVec2(), m_position.add(m_size).remove(1.f).to_ImVec2(), m_outline_color.to_u32(), m_draw_flags, 1.0f);
}

void c_render::draw_triangle(ImDrawList* draw_list, const c_vector_2d& m_first, const c_vector_2d& m_second, const c_vector_2d& m_third, const c_color& m_color, const c_color& m_outline_color, float m_thickness, bool m_outline)
{
    if (m_outline)
        draw_list->AddTriangle(m_first.to_ImVec2(), m_second.to_ImVec2(), m_third.to_ImVec2(), m_outline_color.to_u32(), m_thickness + 1.0f);

    draw_list->AddTriangle(m_first.to_ImVec2(), m_second.to_ImVec2(), m_third.to_ImVec2(), m_color.to_u32(), m_thickness);
}

void c_render::draw_filled_triangle(ImDrawList* draw_list, const c_vector_2d& m_first, const c_vector_2d& m_second, const c_vector_2d& m_third, const c_color& m_color, const c_color& m_outline_color, bool m_outline)
{
    if (m_outline)
        draw_list->AddTriangle(m_first.to_ImVec2(), m_second.to_ImVec2(), m_third.to_ImVec2(), m_outline_color.to_u32(), 2.0f);

    draw_list->AddTriangleFilled(m_first.to_ImVec2(), m_second.to_ImVec2(), m_third.to_ImVec2(), m_color.to_u32());
}

void c_render::draw_circle(ImDrawList* draw_list, const c_vector_2d& m_position, const c_color& m_color, const c_color& m_outline_color, float m_radius, float m_thickness, int m_number_segments, bool m_outline)
{
    if (m_outline)
        draw_list->AddCircle(m_position.to_ImVec2(), m_radius, m_outline_color.to_u32(), m_number_segments, m_thickness + 1.0f);

    draw_list->AddCircle(m_position.to_ImVec2(), m_radius, m_color.to_u32(), m_number_segments, m_thickness);
}

void c_render::draw_filled_circle(ImDrawList* draw_list, const c_vector_2d& m_position, const c_color& m_color, const c_color& m_outline_color, float m_radius, int m_number_segments, bool m_outline)
{
    if (m_outline)
        draw_list->AddCircle(m_position.to_ImVec2(), m_radius, m_outline_color.to_u32(), m_number_segments, 2.0f);

    draw_list->AddCircleFilled(m_position.to_ImVec2(), m_radius, m_color.to_u32(), m_number_segments);
}

void c_render::draw_text(ImDrawList* draw_list, int m_font, const c_vector_2d& m_position, const std::string& m_text, const c_color& m_color, const c_color& m_outline_color, int m_draw_flags)
{
    const auto size = measure_text(m_font, m_text);

    c_vector_2d position = m_position;

    if (m_draw_flags & e_text_flags::text_flag_centered_x)
        position.m_x -= size.m_x * 0.5f;
    
    if (m_draw_flags & e_text_flags::text_flag_centered_y)
        position.m_y -= size.m_y * 0.5f;
    
    if (m_draw_flags & e_text_flags::text_flag_right_align)
        position.m_x -= size.m_x;
    
    if (m_draw_flags & e_text_flags::text_flag_bottom_align)
        position.m_y -= size.m_y;

    if (m_draw_flags & e_text_flags::text_flag_dropshadow)
        draw_list->AddText(m_fonts[m_font], m_fonts[m_font]->LegacySize, position.add(1.f).to_ImVec2(), m_outline_color.adjust_alpha(0.6f).to_u32(), m_text.c_str());
    else if (m_draw_flags & e_text_flags::text_flag_outline) {
        static const std::array<c_vector_2d, 4> offsets = {
            c_vector_2d{ -1, 0 },
            c_vector_2d{ 1, 0 },
            c_vector_2d{ 0, -1 },
            c_vector_2d{ 0, 1 },
        };

        for (const auto& offset : offsets) {
            draw_list->AddText(m_fonts[m_font], m_fonts[m_font]->LegacySize, position.add(offset).to_ImVec2(), m_outline_color.adjust_alpha(0.8f).to_u32(), m_text.c_str());
        }
    }

    draw_list->AddText(m_fonts[m_font], m_fonts[m_font]->LegacySize, position.to_ImVec2(), m_color.to_u32(), m_text.c_str());
}

void c_render::draw_image(ImDrawList* draw_list, int m_texture, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, bool m_outline)
{
    draw_list->AddImage(m_textures[m_texture], m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), { 0.0f, 0.0f }, { 1.0f, 1.0f }, m_color.to_u32());

    if (m_outline)
        draw_list->AddRect(m_position.add(1.f).to_ImVec2(), m_position.add(m_size).remove(1.f).to_ImVec2(), m_outline_color.to_u32(), 0.0f, 0.0f, 1.0f);
}

void c_render::draw_image_rounded(ImDrawList* draw_list, int m_texture, const c_vector_2d& m_position, const c_vector_2d& m_size, const c_color& m_color, const c_color& m_outline_color, float m_rounding, int m_corner_rounding_flags, bool m_outline)
{
    draw_list->AddImageRounded(m_textures[m_texture], m_position.to_ImVec2(), m_position.add(m_size).to_ImVec2(), { 0.0f, 0.0f }, { 1.0f, 1.0f }, m_color.to_u32(), m_rounding, m_corner_rounding_flags);

    if (m_outline)
        draw_list->AddRect(m_position.remove(1.f).to_ImVec2(), m_position.add(m_size).add(1.f).to_ImVec2(), m_outline_color.to_u32(), m_rounding, m_corner_rounding_flags, 1.0f);
}

float c_render::get_frame_time() {
    const auto& io = ImGui::GetIO();

    return io.DeltaTime;
}

c_vector_2d c_render::get_screen_size() {
    const auto& io = ImGui::GetIO();

    return { io.DisplaySize.x, io.DisplaySize.y };
}

c_vector_2d c_render::measure_text(int m_font, const std::string& text)
{
    auto size = m_fonts[m_font]->CalcTextSizeA(m_fonts[m_font]->LegacySize, FLT_MAX, 0.f, text.c_str());

    return { size.x, size.y };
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

ID3D11ShaderResourceView* c_render::create_from_png(ID3D11Device* device, uint8_t* png_data, int png_data_size)
{
    int image_width = 0;
    int image_height = 0;
    int channels = 0;

    stbi_set_flip_vertically_on_load(false);

    const unsigned char* image_data = stbi_load_from_memory(png_data, png_data_size, &image_width, &image_height, &channels, 4);

    if (!image_data)
    {
        return nullptr;
    }

    std::vector<uint8_t> bgra(image_width * image_height * 4);

    for (int i = 0; i < image_width * image_height; ++i)
    {
        bgra[i * 4 + 0] = image_data[i * 4 + 2]; 
        bgra[i * 4 + 1] = image_data[i * 4 + 1]; 
        bgra[i * 4 + 2] = image_data[i * 4 + 0]; 
        bgra[i * 4 + 3] = image_data[i * 4 + 3]; 
    }

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = image_width;
    desc.Height = image_height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA init_data = {};
    init_data.pSysMem = bgra.data();
    init_data.SysMemPitch = image_width * 4;

    ID3D11Texture2D* texture = nullptr;

    if (FAILED(device->CreateTexture2D(&desc, &init_data, &texture)))
    {
        stbi_image_free((void*)image_data);
        return nullptr;
    }

    ID3D11ShaderResourceView* srv = nullptr;

    if (FAILED(device->CreateShaderResourceView(texture, nullptr, &srv)))
    {
        texture->Release();
        stbi_image_free((void*)image_data);
        return nullptr;
    }

    texture->Release();
    stbi_image_free((void*)image_data);

    return srv;
}