#include "bigint.hpp"

bigint::bigint() : _num("0") {}
bigint::~bigint() {}
bigint::bigint(const bigint& other) : _num(other._num) {}
bigint::bigint(const unsigned long long num) 
{
	std::stringstream	s;
	s << num;
	_num = s.str();
	//std::cout << "_num: " << _num << std::endl;
}

bigint::bigint(const std::string& num)
{
	for (size_t i = 0; i < num.size(); i++)
	{
		if (!isdigit(num[i]))
		{
			_num = "0";
			std::cerr << "Error: couldnt construct bigint, setting to 0" << std::endl;
			return ;
		}
	}
	_num = num;
}

bigint	&bigint::operator=(const bigint& other)
{
	_num = other._num;
	return *this;
}

std::string	bigint::getString() const {	return this->_num; }

/****************************************************************************/

bigint	bigint::operator+(const bigint& other) const
{
	bigint	ret(0);
	int		current;
	bool	carry = false;
	std::string::const_reverse_iterator	itA = _num.rbegin();
	std::string::const_reverse_iterator	itB = other._num.rbegin();
	ret._num = "";
	while (itA != _num.rend() || itB != other._num.rend() || carry)
	{
		current = 0;
		if (carry == true)
		{
			current += 1;
			carry = false;
		}
		if (itA != _num.rend())
		{
			current += *itA - '0';
			itA++;
		}
		if (itB != other._num.rend())
		{
			current += *itB - '0';
			itB++;
		}
		if (current >= 10)
		{
			current -= 10;
			carry = true;
		}
		ret._num.insert(ret._num.begin(), current + '0');
	}
	return ret;
}

bigint	bigint::operator+(const unsigned long long other) const
{
	bigint	ret(other);
	return ret + *this;
}

bigint	&bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return *this;
}

bigint	&bigint::operator+=(const unsigned long long other)
{
	*this = *this + other;
	return *this;	
}

bigint	&bigint::operator++()
{
	*this += 1;
	return *this;
}

bigint	bigint::operator++(int)
{
	bigint	ret(*this);
	*this += 1;
	return ret;
}

/****************************************************************************/

bool	bigint::operator==(const bigint& other) const
{
	if (_num.size() != other._num.size())
		return false;
	for (size_t i = 0; i < _num.size(); i++)
	{
		if (_num[i] != other._num[i])
			return false;		
	}
	return true;
}

bool	bigint::operator!=(const bigint& other) const
{
	if (*this == other)
		return false;
	return true;
}

bool	bigint::operator<=(const bigint& other) const
{
	if (_num.size() < other._num.size())
		return true;
	for (size_t i = 0; i < _num.size(); i++)
	{
		if (_num[i] < other._num[i])
			return true;
		if (_num[i] > other._num[i])
			return false;
	}
	return true;
}

bool	bigint::operator>=(const bigint& other) const
{
	if (_num.size() > other._num.size())
		return true;
	for (size_t i = 0; i < _num.size(); i++)
	{
		if (_num[i] > other._num[i])
			return true;
		if (_num[i] < other._num[i])
			return false;
	}
	return true;
}

bool	bigint::operator<(const bigint& other) const
{
	if (_num.size() < other._num.size())
		return true;
	for (size_t i = 0; i < _num.size(); i++)
	{
		if (_num[i] < other._num[i])
			return true;
		if (_num[i] > other._num[i])
			return false;
	}
	return false;
}

bool	bigint::operator>(const bigint& other) const
{
	if (_num.size() > other._num.size())
		return true;
	for (size_t i = 0; i < _num.size(); i++)
	{
		if (_num[i] > other._num[i])
			return true;
		if (_num[i] < other._num[i])
			return false;
	}
	return false;
}

/****************************************************************************/

bigint	bigint::operator<<(const unsigned int shift) const
{
	bigint	ret(*this);

	for (size_t i = 0; i < shift; i++)
		ret._num.append("0");
	return ret;
}

bigint	bigint::operator>>(const unsigned int shift) const
{
	bigint	ret(*this);

	if (ret._num.size() >= shift)
	{
		ret._num = "0";
		return ret;
	}
	for (size_t i = 0; i < shift; i++)
		ret._num.erase(ret._num[ret._num.size()]);
	return ret;
}

bigint	&bigint::operator<<=(const unsigned int shift)
{
	*this = *this << shift;
	return *this;
}

bigint	&bigint::operator>>=(const unsigned int shift)
{
	*this = *this >> shift;
	return *this;
}

/****************************************************************************/

bigint	bigint::operator<<(const bigint& shift) const
{
	bigint	ret;
}

bigint	bigint::operator>>(const bigint& shift) const
{
	
}

bigint	&bigint::operator<<=(const bigint& shift)
{

}

bigint	&bigint::operator>>=(const bigint& shift)
{
	
}


/****************************************************************************/

std::ostream	&operator<<(std::ostream &o, const bigint& rhs)
{
	return (o << rhs.getString());
}