#include "vect2.hpp"

vect2::vect2() : _x(0), _y(0) {}
vect2::vect2(int x, int y) : _x(x), _y(y) {}
vect2::vect2(const vect2& other) : _x(other._x), _y(other._y) {}
vect2::~vect2() {}

/****************************************************************************/

vect2	&vect2::operator=(const vect2& other)
{
	_x = other._x;
	_y = other._y;
	return *this;
}

int		&vect2::operator[](const int index)
{
	if (index <= 0)
		return _x;
	else
		return _y;
}

int		vect2::operator[](const int index) const
{
	if (index <= 0)
		return _x;
	else
		return _y;
}

/****************************************************************************/

vect2	vect2::operator+(const int rhs) const
{
	vect2	ret(*this);
	ret._x += rhs;
	ret._y += rhs;
	return ret;
}

vect2	vect2::operator-(const int rhs) const
{
	vect2	ret(*this);
	ret._x -= rhs;
	ret._y -= rhs;
	return ret;
}

vect2	vect2::operator*(const int rhs) const
{
	vect2	ret(*this);
	ret._x *= rhs;
	ret._y *= rhs;
	return ret;
}

vect2	vect2::operator+(const vect2& rhs) const
{
	vect2	ret(*this);
	ret._x += rhs._x;
	ret._y += rhs._y;
	return ret;
}

vect2	vect2::operator-(const vect2& rhs) const
{
	vect2	ret(*this);
	ret._x -= rhs._x;
	ret._y -= rhs._y;
	return ret;
}

vect2	vect2::operator-() const
{
	vect2	ret(*this);
	return ret *= -1;
}

vect2	vect2::operator*(const vect2& rhs) const
{
	vect2	ret(*this);
	ret._x *= rhs._x;
	ret._y *= rhs._y;
	return ret;
}

/****************************************************************************/

vect2	&vect2::operator+=(const int rhs)
{
	*this = *this + rhs;
	return *this;
}

vect2	&vect2::operator-=(const int rhs)
{
	*this = *this - rhs;
	return *this;	
}

vect2	&vect2::operator*=(const int rhs)
{
	*this = *this * rhs;
	return *this;	
}

vect2	&vect2::operator+=(const vect2& rhs)
{
	*this = *this + rhs;
	return *this;
}

vect2	&vect2::operator-=(const vect2& rhs)
{
	*this = *this - rhs;
	return *this;	
}

vect2	&vect2::operator*=(const vect2& rhs)
{
	*this = *this * rhs;
	return *this;	
}

/****************************************************************************/

vect2	&vect2::operator++()
{
	*this += 1;
	return *this;
}

vect2	&vect2::operator--()
{
	*this -= 1;
	return *this;
}

vect2	vect2::operator++(int)
{
	vect2	ret(*this);
	*this += 1;
	return ret;
}

vect2	vect2::operator--(int)
{
	vect2	ret(*this);
	*this -= 1;
	return ret;	
}

/****************************************************************************/

bool	vect2::operator==(const vect2& rhs) const
{
	if (_x == rhs._x && _y == rhs._y)
		return true;
	return false;
}

bool	vect2::operator!=(const vect2& rhs) const
{
	if (_x != rhs._x && _y != rhs._y)
		return true;
	return false;	
}

/****************************************************************************/

vect2	operator*(int lhs, const vect2& rhs)
{
	vect2	ret(rhs);
	return ret * lhs;
}

std::ostream	&operator<<(std::ostream &o, const vect2 &v)
{
	return  ( o << "{" << v[0] << ", " << v[1] << "}" );
}