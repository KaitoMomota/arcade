#include "Transform.hpp"

Position::Position()
{
    this->_x = 0.0f;
    this->_y = 0.0f;
}

Position::Position(double x, double y)
{
    this->_x = x;
    this->_y = y;
}

Position::Position(const Position &other)
{
    this->_x = other.getX();
    this->_y = other.getY();
}

void Position::setX(double x)
{
    this->_x = x;
}

void Position::setY(double y)
{
    this->_y = y;
}

void Position::setPosition(double x, double y)
{
    this->_x = x;
    this->_y = y;
}

double Position::getX() const
{
    return this->_x;
}

double Position::getY() const
{
    return this->_y;
}

bool Position::operator==(const Position &other)
{
    return this->_x == other.getX() && this->_y == other.getY();
}

bool Position::operator!=(const Position &other)
{
    return !this->operator==(other);
}

Position &Position::operator+=(const Position &other)
{
    this->_x += other.getX();
    this->_y += other.getY();
    return *this;
}

Position &Position::operator-=(const Position &other)
{
    this->_x -= other.getX();
    this->_y -= other.getY();
    return *this;
}

Position Position::operator+(const Position &other)
{
    return Position(this->_x + other.getX(), this->_y + other.getY());
}

Position Position::operator-(const Position &other)
{
    return Position(this->_x - other.getX(), this->_y - other.getY());
}

void Position::operator=(const Position &other)
{
    this->_x = other.getX();
    this->_y = other.getY();
}

Rotation::Rotation()
{
    this->_degrees = 0.0f;
}

Rotation::Rotation(double degrees)
{
    this->_degrees = degrees;
}

void Rotation::setDegrees(double degrees)
{
    this->_degrees = degrees;
}

double Rotation::getDegrees() const
{
    return this->_degrees;
}

Rotation &Rotation::operator+=(double degrees)
{
    this->_degrees += degrees;
    return *this;
}

Rotation &Rotation::operator-=(double degrees)
{
   this->_degrees -= degrees;
   return *this;
}

Rotation Rotation::operator+(double degrees)
{
    return Rotation(this->_degrees + degrees);
}

Rotation Rotation::operator-(double degrees)
{
    return Rotation(this->_degrees - degrees);
}

Rotation::operator double() const
{
    return this->_degrees;
}

void Rotation::operator=(double degrees)
{
    this->_degrees = degrees;
}

Transform::Transform(const Position &position, const Rotation &rotation, const Size &size)
{
    this->_position = position;
    this->_rotation = rotation;
    this->_size = size;
}

Transform::Transform(const Position &position, double degrees, const Size &size)
{
    this->_position = position;
    this->_rotation = degrees;
    this->_size = size;
}

Position &Transform::getPosition()
{
    return this->_position;
}

const Position &Transform::getPosition() const
{
    return this->_position;
}

Size &Transform::getSize()
{
    return this->_size;
}

const Size &Transform::getSize() const
{
    return this->_size;
}

Rotation &Transform::getRotation()
{
    return this->_rotation;
}

const Rotation &Transform::getRotation() const
{
    return this->_rotation;
}
