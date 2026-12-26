#include "triangle.hpp"
#include "numeric.hpp"
#include <cmath>

Triangle::Triangle(const Point& first, const Point& second, const Point& third) {
  vertices_ = {first, second, third};
}

Point Triangle::FindCircumcenter() const {
  const Point& a = vertices_[0];
  const Point& b = vertices_[1];
  const Point& c = vertices_[2];

  double denom = 2.0 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
  double scale = Distance(a, b) * Distance(a, c);
  if (std::abs(denom) <= 1e-12 * scale) {
    return Centroid();
  }

  double a2 = a.x * a.x + a.y * a.y;
  double b2 = b.x * b.x + b.y * b.y;
  double c2 = c.x * c.x + c.y * c.y;

  double cx = (a2 * (b.y - c.y) + b2 * (c.y - a.y) + c2 * (a.y - b.y)) / denom;
  double cy = (a2 * (c.x - b.x) + b2 * (a.x - c.x) + c2 * (b.x - a.x)) / denom;
  return Point(cx, cy);
}

Circle Triangle::CircumscribedCircle() const {
  Point center = FindCircumcenter();
  return Circle(center, Distance(center, vertices_[0]));
}

Circle Triangle::InscribedCircle() const {
  const Point& a = vertices_[0];
  const Point& b = vertices_[1];
  const Point& c = vertices_[2];

  double side_a = Distance(b, c);
  double side_b = Distance(a, c);
  double side_c = Distance(a, b);
  double perim = side_a + side_b + side_c;

  Point center((side_a * a.x + side_b * b.x + side_c * c.x) / perim,
               (side_a * a.y + side_b * b.y + side_c * c.y) / perim);
  double radius = 2.0 * Area() / perim;
  return Circle(center, radius);
}

Point Triangle::Centroid() const {
  return Point((vertices_[0].x + vertices_[1].x + vertices_[2].x) / 3.0,
               (vertices_[0].y + vertices_[1].y + vertices_[2].y) / 3.0);
}

Point Triangle::Orthocenter() const {
  Point circum = FindCircumcenter();
  Point cent = Centroid();
  return Point(3.0 * cent.x - 2.0 * circum.x, 3.0 * cent.y - 2.0 * circum.y);
}

Line Triangle::EulerLine() const {
  Point circum = FindCircumcenter();
  Point ortho = Orthocenter();
  if (Distance(circum, ortho) > kGeomEps) {
    return Line(circum, ortho);
  }
  Point cent = Centroid();
  if (Distance(circum, cent) > kGeomEps) {
    return Line(circum, cent);
  }
  return Line(circum, vertices_[0]);
}

Circle Triangle::NinePointsCircle() const {
  Point circum = FindCircumcenter();
  Point ortho = Orthocenter();
  Point center((circum.x + ortho.x) / 2.0, (circum.y + ortho.y) / 2.0);
  return Circle(center, Distance(circum, vertices_[0]) / 2.0);
}
