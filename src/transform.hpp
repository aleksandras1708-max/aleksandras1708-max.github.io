#pragma once

#include "point.hpp"
#include "line.hpp"
#include "vector.hpp"

Point RotatePoint(const Point& p, const Point& center, double angle);
Point ReflectPoint(const Point& p, const Point& center);
Point ReflectPoint(const Point& p, const Line& axis);
Point ScalePoint(const Point& p, const Point& center, double coeff);
