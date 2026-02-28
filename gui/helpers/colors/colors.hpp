#pragma once
#include <globals.hpp>

class c_color
{
public:
    std::uint32_t r{}, g{}, b{}, a{};
public:
    c_color() = default;
    c_color(std::uint32_t r, std::uint32_t g, std::uint32_t b, std::uint32_t a);
    c_color(int r, int g, int b, int a);
    c_color(double r_, double g_, double b_, double a_);
    c_color(float r, float g, float b, float);

    c_color adjust_alpha(float multiplier) const;

    static c_color hsba(float hue, float saturation, float brightness, float alpha);
    static c_color interpolate(const c_color& from, const c_color& to, float t);
    static c_color hex_to_rgb(const std::string hex_color);

    std::uint32_t to_u32() const;
};