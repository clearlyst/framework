#include "colors.hpp"

c_color::c_color(std::uint8_t r_, std::uint8_t g_, std::uint8_t b_, std::uint8_t a_) : r(r_), g(g_), b(b_), a(a_) { }

c_color::c_color(int r_, int g_, int b_, int a_)
{
    r = static_cast<std::uint8_t>(std::clamp(r_, 0, 255));
    g = static_cast<std::uint8_t>(std::clamp(g_, 0, 255));
    b = static_cast<std::uint8_t>(std::clamp(b_, 0, 255));
    a = static_cast<std::uint8_t>(std::clamp(a_, 0, 255));
}

c_color::c_color(float r_, float g_, float b_, float a_)
{
    r = static_cast<std::uint8_t>(std::clamp(r_, 0.0f, 1.0f) * 255.f);
    g = static_cast<std::uint8_t>(std::clamp(g_, 0.0f, 1.0f) * 255.f);
    b = static_cast<std::uint8_t>(std::clamp(b_, 0.0f, 1.0f) * 255.f);
    a = static_cast<std::uint8_t>(std::clamp(a_, 0.0f, 1.0f) * 255.f);
}

c_color c_color::adjust_alpha(float multiplier) const
{
    multiplier = std::clamp(multiplier, 0.0f, 1.0f);

    c_color result = *this;
    result.a = static_cast<std::uint8_t>(a * multiplier);

    return result;
}

c_color c_color::hsba(float hue, float saturation, float brightness, float alpha)
{
    hue = std::fmod(hue, 1.0f);

    if (hue < 0.0f)
        hue += 1.0f;

    float h = hue * 6.0f;
    int i = static_cast<int>(h);
    float f = h - i;

    float p = brightness * (1.0f - saturation);
    float q = brightness * (1.0f - saturation * f);
    float t = brightness * (1.0f - saturation * (1.0f - f));

    float r_ = 0.f, g_ = 0.f, b_ = 0.f;

    switch (i % 6)
    {
        case 0: r_ = brightness; g_ = t;         b_ = p;        break;
        case 1: r_ = q;          g_ = brightness; b_ = p;        break;
        case 2: r_ = p;          g_ = brightness; b_ = t;        break;
        case 3: r_ = p;          g_ = q;          b_ = brightness; break;
        case 4: r_ = t;          g_ = p;          b_ = brightness; break;
        case 5: r_ = brightness; g_ = p;          b_ = q;        break;
    }

    return c_color(r_, g_, b_, alpha);
}

c_color c_color::interpolate(const c_color& from, const c_color& to, float t)
{
    t = std::clamp(t, 0.0f, 1.0f);

    /* make another file math.h */
    auto lerp = [](std::uint8_t a, std::uint8_t b, float t_val)
    {
         return static_cast<std::uint8_t>(a + (b - a) * t_val);
    };

    return c_color(
        lerp(from.r, to.r, t),
        lerp(from.g, to.g, t),
        lerp(from.b, to.b, t),
        lerp(from.a, to.a, t)
    );
}

c_color c_color::hex_to_rgb(std::string hex) {
    if (hex.empty())
        return c_color(0, 0, 0);

    unsigned int value = std::stoul(hex[0] == '#' ? hex.substr(1) : hex, nullptr, 16);

    int red, green, blue, alpha;

    if (hex.length() <= 7) { 
        red = (value >> 16) & 0xFF;
        green = (value >> 8) & 0xFF;
        blue = value & 0xFF;
        alpha = 255;
    }
    else { 
        red = (value >> 24) & 0xFF;
        green = (value >> 16) & 0xFF;
        blue = (value >> 8) & 0xFF;
        alpha = value & 0xFF;
    }

    return c_color(red, green, blue);
}

std::uint32_t c_color::to_u32() const
{
    return (static_cast<std::uint32_t>(a) << 24) | (static_cast<std::uint32_t>(r) << 16) | (static_cast<std::uint32_t>(g) << 8) | static_cast<std::uint32_t>(b);
}