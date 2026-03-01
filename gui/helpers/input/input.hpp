#pragma once
#include "../vector/vector.hpp"
#include "enums.hpp"

class c_input
{
public:
	void set_cursor(int cursor);
	void set_can_change_cursor(bool state);

	float get_mouse_wheel();
	c_vector_2d get_mouse_pos();
	c_vector_2d get_mouse_delta();

	bool is_in_bounds(const c_vector_2d& min, const c_vector_2d& max);

	bool is_mouse_clicked(int key, bool repeat = false);
	bool is_mouse_double_clicked(int key);
	bool is_mouse_down(int key);
	bool is_mouse_released(int key);

	bool is_key_pressed(int key, bool repeat = true);
	bool is_key_down(int key);
	bool is_key_released(int key);

	float get_key_press_length(int key);
	float get_mouse_click_length(int key);
};