#include "vector.hpp"
#include "numeric.hpp"
#include <cmath>

Vector::Vector(double x_val, double y_val) {
  x = x_val;
  y = y_val;
}

double Vector::Length() const {
  return std::sqrt(x * x + y * y);
}

Vector Vector::Normalized() const {
  double len = Length();
  if (len == 0.0) {
    return Vector(0.0, 0.0);
  }
  return Vector(x / len, y / len);
}

Vector Vector::Normal() const {
  return Vector(-y, x);
}

Vector Vector::Rotated(double angle_deg) const {
  double rad = angle_deg * kGeomPi / 180.0;
  double cs = std::cos(rad);
  double sn = std::sin(rad);
  return Vector(x * cs - y * sn, x * sn + y * cs);
}

double Vector::Dot(const Vector& other) const {
  return x * other.x + y * other.y;
}

double Vector::Cross(const Vector& other) const {
  return x * other.y - y * other.x;
}

Vector Vector::operator+(const Vector& other) const {
  return Vector(x + other.x, y + other.y);
}

Vector Vector::operator-(const Vector& other) const {
  return Vector(x - other.x, y - other.y);
}

Vector Vector::operator*(double k) const {
  return Vector(x * k, y * k);
}

Vector Vector::operator-() const {
  return Vector(-x, -y);
}

Vector operator*(double k, const Vector& v) {
  return Vector(k * v.x, k * v.y);
}

Point operator+(const Point& p, const Vector& v) {
  return Point(p.x + v.x, p.y + v.y);
}

Point operator-(const Point& p, const Vector& v) {
  return Point(p.x - v.x, p.y - v.y);
}

Vector operator-(const Point& a, const Point& b) {
  return Vector(a.x - b.x, a.y - b.y);
}
