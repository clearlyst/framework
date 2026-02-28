#pragma once
#include "globals.hpp"

class c_vector_2d
{
public:
	float m_x{}, m_y{};
public:
	c_vector_2d(float m_x = 0.f, float m_y = 0.f);

	bool is_zero() const;
	c_vector_2d add(float offset) const;
	c_vector_2d remove(float offset) const;
	c_vector_2d add(c_vector_2d offset) const;
	c_vector_2d remove(c_vector_2d offset) const;
public:
	c_vector_2d operator+(const c_vector_2d& other) const {
		return { m_x + other.m_x, m_y + other.m_y };
	}

	c_vector_2d operator-(const c_vector_2d& other) const {
		return { m_x - other.m_x, m_y - other.m_y };
	}

	operator ImVec2() const {
		return ImVec2(m_x, m_y);
	}
};