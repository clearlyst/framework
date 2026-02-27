#pragma once
#include "globals.hpp"

class c_vector_2d
{
public:
	float m_x{}, m_y{};
public:
	c_vector_2d(float m_x = 0.f, float m_y = 0.f);

	bool is_zero() const;
};