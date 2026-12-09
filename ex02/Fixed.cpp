#include <iostream>
#include <cmath>
#include "Fixed.hpp"

Fixed::Fixed(void) : _rawBits(0)
{
}

Fixed::Fixed(int const value)
{
	this->_rawBits = value << _fractionalBits;
}

Fixed::Fixed(float const value)
{
	this->_rawBits = static_cast<int>(roundf(value * (1 << _fractionalBits)));
}

Fixed::Fixed(Fixed const &src)
{
	*this = src;
}

Fixed	&Fixed::operator=(Fixed const &rhs)
{
	if (this != &rhs)
		this->_rawBits = rhs.getRawBits();
	return (*this);
}

Fixed::~Fixed(void)
{
}

int	Fixed::getRawBits(void) const
{
	return (this->_rawBits);
}

void	Fixed::setRawBits(int const raw)
{
	this->_rawBits = raw;
}

float	Fixed::toFloat(void) const
{
	return (static_cast<float>(this->_rawBits) / static_cast<float>(1 << _fractionalBits));
}

int	Fixed::toInt(void) const
{
	return (this->_rawBits >> _fractionalBits);
}

bool	Fixed::operator>(Fixed const &rhs) const
{
	return (this->_rawBits > rhs._rawBits);
}

bool	Fixed::operator<(Fixed const &rhs) const
{
	return (this->_rawBits < rhs._rawBits);
}

bool	Fixed::operator>=(Fixed const &rhs) const
{
	return (this->_rawBits >= rhs._rawBits);
}

bool	Fixed::operator<=(Fixed const &rhs) const
{
	return (this->_rawBits <= rhs._rawBits);
}

bool	Fixed::operator==(Fixed const &rhs) const
{
	return (this->_rawBits == rhs._rawBits);
}

bool	Fixed::operator!=(Fixed const &rhs) const
{
	return (this->_rawBits != rhs._rawBits);
}

Fixed	Fixed::operator+(Fixed const &rhs) const
{
	Fixed	result;

	result.setRawBits(this->_rawBits + rhs._rawBits);
	return (result);
}

Fixed	Fixed::operator-(Fixed const &rhs) const
{
	Fixed	result;

	result.setRawBits(this->_rawBits - rhs._rawBits);
	return (result);
}

Fixed	Fixed::operator*(Fixed const &rhs) const
{
	Fixed	result;

	result.setRawBits(static_cast<int>(
		(static_cast<long>(this->_rawBits) * rhs._rawBits) >> _fractionalBits));
	return (result);
}

Fixed	Fixed::operator/(Fixed const &rhs) const
{
	Fixed	result;

	result.setRawBits(static_cast<int>(
		(static_cast<long>(this->_rawBits) << _fractionalBits) / rhs._rawBits));
	return (result);
}

Fixed	&Fixed::operator++(void)
{
	this->_rawBits++;
	return (*this);
}

Fixed	Fixed::operator++(int)
{
	Fixed	old(*this);

	this->_rawBits++;
	return (old);
}

Fixed	&Fixed::operator--(void)
{
	this->_rawBits--;
	return (*this);
}

Fixed	Fixed::operator--(int)
{
	Fixed	old(*this);

	this->_rawBits--;
	return (old);
}

Fixed	&Fixed::min(Fixed &a, Fixed &b)
{
	if (a < b)
		return (a);
	return (b);
}

Fixed const	&Fixed::min(Fixed const &a, Fixed const &b)
{
	if (a < b)
		return (a);
	return (b);
}

Fixed	&Fixed::max(Fixed &a, Fixed &b)
{
	if (a > b)
		return (a);
	return (b);
}

Fixed const	&Fixed::max(Fixed const &a, Fixed const &b)
{
	if (a > b)
		return (a);
	return (b);
}

std::ostream	&operator<<(std::ostream &out, Fixed const &value)
{
	out << value.toFloat();
	return (out);
}