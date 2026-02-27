#include "globals.hpp"

class c_animation_controller_t {
public:

    enum class ease_type {
        in_circ,
        out_circ,
        in_out_circ,
        in_quad,
        out_quad,
        in_out_quad
    };

    struct anim_context_t {
        float value = 0.f;

        void adjust(float adjust_to, bool clamp = true) {
            if (clamp)
                value = std::clamp(adjust_to, 0.f, 1.f);
            else
                value = adjust_to;
        }
    };

public:

    c_animation_controller_t() = default;
    ~c_animation_controller_t() = default;

    void set_child(const std::string& child) {
        current_child = child;
    }

    anim_context_t& get(const std::string& id) {
        const uint32_t hash = make_hash(id);
        return animations[hash];
    }

    void clear() {
        animations.clear();
    }

    static float ease(ease_type type, float t) {
        t = std::clamp(t, 0.f, 1.f);

        switch (type) {
        case ease_type::in_circ:
            return 1.f - std::sqrt(1.f - t * t);

        case ease_type::out_circ:
            return std::sqrt(1.f - (t - 1.f) * (t - 1.f));

        case ease_type::in_out_circ:
            return t < 0.5f ? (1.f - std::sqrt(1.f - (2.f * t) * (2.f * t))) * 0.5f : (std::sqrt(1.f - std::pow(-2.f * t + 2.f, 2.f)) + 1.f) * 0.5f;

        case ease_type::in_quad:
            return t * t;

        case ease_type::out_quad:
            return 1.f - (1.f - t) * (1.f - t);

        case ease_type::in_out_quad:
            return t < 0.5f ? 2.f * t * t : 1.f - std::pow(-2.f * t + 2.f, 2.f) * 0.5f;

        default:
            return t;
        }
    }

    /* make another file math.h */
    static float lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

    /* make another file math.h */
    static float smooth_lerp(float a, float b, float t) {
        float smooth = t * t * (3.f - 2.f * t);
        return a + smooth * (b - a);
    }

    /* make another file math.h */
    static float min_delta_time(float scale = 1.f) {
        return (1.f / 0.2f) * 0.010f * scale;
    }

private:
    uint32_t make_hash(const std::string& id) const {
        return static_cast<uint32_t>(std::hash<std::string>{}(id + current_child));
    }
private:
    std::unordered_map<uint32_t, anim_context_t> animations;
    std::string current_child;
};