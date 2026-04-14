#ifndef BIGINT_HPP
# define BIGINT_HPP

#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

class bigint
{
	private:
		std::string	_num;
	public:
		bigint();
		~bigint();
		bigint(const bigint& other);
		bigint(const unsigned long long num);
		bigint(const std::string& num);
		bigint &operator=(const bigint& other);
		std::string	getString() const;

		bigint	operator+(const bigint& other) const;
		bigint	operator+(const unsigned long long other) const;
		bigint	&operator+=(const bigint& other);
		bigint	&operator+=(const unsigned long long other);
		bigint	&operator++();
		bigint	operator++(int);

		bool	operator==(const bigint& other) const;
		bool	operator!=(const bigint& other) const;
		bool	operator<=(const bigint& other) const;
		bool	operator>=(const bigint& other) const;
		bool	operator<(const bigint& other) const;
		bool	operator>(const bigint& other) const;

		bigint	operator<<(const unsigned int shift) const;
		bigint	operator>>(const unsigned int shift) const;
		bigint	&operator<<=(const unsigned int shift);
		bigint	&operator>>=(const unsigned int shift);

		bigint	operator<<(const bigint& shift) const;
		bigint	operator>>(const bigint& shift) const;
		bigint	&operator<<=(const bigint& shift);
		bigint	&operator>>=(const bigint& shift);
};

std::ostream	&operator<<(std::ostream &o, const bigint& rhs);

#endif