#pragma once

const double kGeomEps = 1e-9;
const double kGeomPi = 3.14159265358979323846;

bool AreEqual(double a, double b);

struct Point {
  double x = 0.0;
  double y = 0.0;

  Point() = default;
  Point(double x_val, double y_val);
};

bool operator==(const Point& lhs, const Point& rhs);
bool operator!=(const Point& lhs, const Point& rhs);
double Distance(const Point& lhs, const Point& rhs);
