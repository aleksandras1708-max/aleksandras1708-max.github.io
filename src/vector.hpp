#pragma once

#include "point.hpp"

class Vector {
 public:
  double x = 0.0;
  double y = 0.0;

  Vector() = default;
  Vector(double x_val, double y_val);

  double Length() const;
  Vector Normalized() const;
  Vector Normal() const;
  Vector Rotated(double angle_deg) const;

  double Dot(const Vector& other) const;
  double Cross(const Vector& other) const;

  Vector operator+(const Vector& other) const;
  Vector operator-(const Vector& other) const;
  Vector operator*(double k) const;
  Vector operator-() const;
};

Vector operator*(double k, const Vector& v);
Point operator+(const Point& p, const Vector& v);
Point operator-(const Point& p, const Vector& v);
Vector operator-(const Point& a, const Point& b);
