#include "vector.hpp"

c_vector_2d::c_vector_2d(float m_x, float m_y) : m_x(m_x), m_y(m_y) { }

bool c_vector_2d::is_zero() const
{
	return (std::fpclassify(this->m_x) == FP_ZERO && std::fpclassify(this->m_y) == FP_ZERO);
}

c_vector_2d c_vector_2d::add_offset(float offset) const
{
	c_vector_2d result = *this;
	result.m_x = static_cast<std::uint8_t>(m_x + offset);
	result.m_y = static_cast<std::uint8_t>(m_y + offset);
	
	return result;
}

c_vector_2d c_vector_2d::remove_offset(float offset) const
{
	c_vector_2d result = *this;
	result.m_x = static_cast<std::uint8_t>(m_x - offset);
	result.m_y = static_cast<std::uint8_t>(m_y - offset);

	return result;
}
