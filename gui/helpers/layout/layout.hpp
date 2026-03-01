#pragma once
#include "../vector/vector.hpp"
#include "include.h"

class c_layout_item {
    friend class c_element;

    lay_context* ctx_;
    lay_id item_;

public:
    c_layout_item();
    c_layout_item(lay_context* ctx, lay_id item);
    c_layout_item(lay_context* ctx);

    lay_vec2 get_size() const;
    lay_vec4 get_margins() const;
    lay_vec4 get_rect() const;

    void set_size(const lay_vec2& size);
    void set_margins(const lay_vec4& margins);

    void set_size(lay_scalar x, lay_scalar y);
    void set_margins(lay_scalar left, lay_scalar top, lay_scalar right, lay_scalar bottom);

    void run();
    void clear_item_break();

    void push(const c_layout_item& child);
    void insert(const c_layout_item& child);

    void set_contain(int flags);
    void set_behave(int flags);

    bool is_valid() const;

    c_layout_item& size(const lay_vec2& size);
    c_layout_item& size(float x, float y);
    c_layout_item& margins(const lay_vec4& margins);
    c_layout_item& margins(lay_scalar left, lay_scalar top, lay_scalar right, lay_scalar bottom);
    c_layout_item& contain(int flags);
    c_layout_item& behave(int flags);

    c_layout_item new_item(int behave = 0, int contain = 0);

    c_layout_item begin() const;
    c_layout_item end() const;
    c_layout_item next() const;

    bool operator==(const c_layout_item& rhs) const;
    bool operator!=(const c_layout_item& rhs) const;
};

class c_layout {
    lay_context ctx;

public:
    c_layout();
    ~c_layout();

    c_layout_item item(int behave = 0, int contain = 0);
    
    void run();
    void reset();
    void reserve(lay_id capacity);

    std::pair<c_vector_2d, c_vector_2d> rect_to_pos_size(const lay_vec4& rect);
};