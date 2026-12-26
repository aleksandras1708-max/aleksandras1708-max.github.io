#include "transform.hpp"

Point RotatePoint(const Point& p, const Point& center, double angle) {
  Vector v = p - center;
  return center + v.Rotated(angle);
}

Point ReflectPoint(const Point& p, const Point& center) {
  return Point(2.0 * center.x - p.x, 2.0 * center.y - p.y);
}

Point ReflectPoint(const Point& p, const Line& axis) {
  double a = axis.GetA();
  double b = axis.GetB();
  double c = axis.GetC();
  double denom = a * a + b * b;
  double t = (a * p.x + b * p.y + c) / denom;
  return Point(p.x - 2.0 * t * a, p.y - 2.0 * t * b);
}

Point ScalePoint(const Point& p, const Point& center, double coeff) {
  Vector v = p - center;
  return center + v * coeff;
}
