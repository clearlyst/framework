#pragma once
#include <globals.hpp>

class c_color
{
public:
    std::uint8_t r{}, g{}, b{}, a{};
public:
    c_color() = default;
    c_color(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255);
    c_color(int r, int g, int b, int a = 255);
    c_color(float r, float g, float b, float a = 1.0f);

    c_color adjust_alpha(float multiplier) const;

    static c_color hsba(float hue, float saturation, float brightness, float alpha = 1.0f);
    static c_color interpolate(const c_color& from, const c_color& to, float t);
    static c_color hex_to_rgb(std::string hex_color);

    std::uint32_t to_u32() const;
};