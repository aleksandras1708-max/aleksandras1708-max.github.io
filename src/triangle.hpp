#pragma once

#include "polygon.hpp"
#include "ellipse.hpp"
#include "circle.hpp"

class Triangle : public Polygon {
 private:
  Point FindCircumcenter() const;

 public:
  Triangle(const Point& first, const Point& second, const Point& third);

  Circle CircumscribedCircle() const;
  Circle InscribedCircle() const;
  Point Centroid() const;
  Point Orthocenter() const;
  Line EulerLine() const;
  Circle NinePointsCircle() const;
};
