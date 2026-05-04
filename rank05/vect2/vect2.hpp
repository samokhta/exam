#ifndef VECT2_HPP
# define VECT2_HPP

#include <iostream>

class vect2
{
	private:
		int	_x;
		int	_y;
	public:
		vect2();
		vect2(int x, int y);
		vect2(const vect2& other);
		~vect2();

		vect2	&operator=(const vect2& other);
		int		&operator[](const int index);
		int		operator[](const int index) const;

		vect2	operator*(const int rhs) const;
		vect2	operator+(const int rhs) const;
		vect2	operator-(const int rhs) const;
		vect2	operator-() const;
		vect2	operator*(const vect2& rhs) const;
		vect2	operator+(const vect2& rhs) const;
		vect2	operator-(const vect2& rhs) const;

		vect2	&operator+=(const int rhs);
		vect2	&operator-=(const int rhs);
		vect2	&operator*=(const int rhs);
		vect2	&operator+=(const vect2& rhs);
		vect2	&operator-=(const vect2& rhs);
		vect2	&operator*=(const vect2& rhs);

		vect2	&operator++();	//pre
		vect2	&operator--();
		vect2	operator++(int);//post
		vect2	operator--(int);

		bool	operator==(const vect2& rhs) const;
		bool	operator!=(const vect2& rhs) const;
};

vect2			operator*(int lhs, const vect2& rhs);
std::ostream	&operator<<(std::ostream &o, const vect2 &v);

#endif