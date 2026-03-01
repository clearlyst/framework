#include "vector.hpp"

c_vector_2d::c_vector_2d(float m_x, float m_y) : m_x(m_x), m_y(m_y) { }

bool c_vector_2d::is_zero() const
{
	return (this->m_x == NULL && this->m_y == NULL);
}

c_vector_2d c_vector_2d::add(float offset) const
{
	c_vector_2d result = *this;
	result.m_x = m_x + offset;
	result.m_y = m_y + offset;
	
	return result;
}

c_vector_2d c_vector_2d::remove(float offset) const
{
	c_vector_2d result = *this;
	result.m_x = m_x - offset;
	result.m_y = m_y - offset;

	return result;
}

c_vector_2d c_vector_2d::add(c_vector_2d offset) const
{
	c_vector_2d result = *this;
	result.m_x = m_x + offset.m_x;
	result.m_y = m_y + offset.m_y;

	return result;
}

c_vector_2d c_vector_2d::remove(c_vector_2d offset) const
{
	c_vector_2d result = *this;
	result.m_x = m_x - offset.m_x;
	result.m_y = m_y - offset.m_y;

	return result;
}

ImVec2 c_vector_2d::to_ImVec2() const
{
	c_vector_2d result = *this;
	return { result.m_x, result.m_y };
}