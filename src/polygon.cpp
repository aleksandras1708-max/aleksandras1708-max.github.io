#include "polygon.hpp"
#include "numeric.hpp"
#include "transform.hpp"
#include <algorithm>
#include <cmath>

static bool CheckSameVertices(const std::vector<Point>& a, const std::vector<Point>& b) {
  size_t n = a.size();
  if (b.size() != n) {
    return false;
  }
  if (n == 0) {
    return true;
  }
  for (size_t shift = 0; shift < n; shift++) {
    bool same_fwd = true;
    bool same_rev = true;
    for (size_t i = 0; i < n; i++) {
      if (a[i] != b[(shift + i) % n]) {
        same_fwd = false;
      }
      if (a[i] != b[(n + shift - i) % n]) {
        same_rev = false;
      }
    }
    if (same_fwd || same_rev) {
      return true;
    }
  }
  return false;
}

static bool CheckPolygonsMatch(const std::vector<Point>& a, const std::vector<Point>& b,
                               bool allow_scale) {
  size_t n = a.size();
  if (b.size() != n) {
    return false;
  }
  if (n < 3) {
    return true;
  }

  for (int rev = 0; rev < 2; rev++) {
    std::vector<Point> cand = b;
    if (rev == 1) {
      std::reverse(cand.begin(), cand.end());
    }

    for (size_t shift = 0; shift < n; shift++) {
      double scale = 1.0;
      if (allow_scale) {
        double len_b = Distance(cand[shift], cand[(shift + 1) % n]);
        if (len_b > 0.0) {
          scale = Distance(a[0], a[1]) / len_b;
        }
      }

      bool ok = true;
      for (size_t i = 0; i < n; i++) {
        size_t j = (shift + i) % n;

        Vector edge_a = a[(i + 1) % n] - a[i];
        Vector edge_b = cand[(j + 1) % n] - cand[j];
        double len_a = edge_a.Length();
        double len_b = edge_b.Length();

        if (!AreEqual(len_a, scale * len_b)) {
          ok = false;
          break;
        }

        Vector next_a = a[(i + 2) % n] - a[(i + 1) % n];
        Vector next_b = cand[(j + 2) % n] - cand[(j + 1) % n];
        double next_len_a = next_a.Length();
        double next_len_b = next_b.Length();

        if (len_a >= kGeomEps && next_len_a >= kGeomEps && len_b >= kGeomEps && next_len_b >= kGeomEps) {
          double cos_a = edge_a.Dot(next_a) / (len_a * next_len_a);
          double cos_b = edge_b.Dot(next_b) / (len_b * next_len_b);
          double sin_a = std::abs(edge_a.Cross(next_a)) / (len_a * next_len_a);
          double sin_b = std::abs(edge_b.Cross(next_b)) / (len_b * next_len_b);

          if (!AreEqual(cos_a, cos_b) || !AreEqual(sin_a, sin_b)) {
            ok = false;
            break;
          }
        }
      }

      if (ok) {
        return true;
      }
    }
  }
  return false;
}

Polygon::Polygon(const std::vector<Point>& vertices) {
  vertices_ = vertices;
}

Polygon::Polygon(std::initializer_list<Point> vertices) {
  vertices_ = vertices;
}

size_t Polygon::VerticesCount() const {
  return vertices_.size();
}

const std::vector<Point>& Polygon::GetVertices() const {
  return vertices_;
}

bool Polygon::IsConvex() const {
  size_t n = vertices_.size();
  if (n < 3) {
    return false;
  }
  int sign = 0;
  for (size_t i = 0; i < n; i++) {
    Point p1 = vertices_[i];
    Point p2 = vertices_[(i + 1) % n];
    Point p3 = vertices_[(i + 2) % n];
    Vector e1 = p2 - p1;
    Vector e2 = p3 - p2;
    double cross = e1.Cross(e2);
    if (cross == 0.0) {
      continue;
    }
    int cur = 1;
    if (cross < 0.0) {
      cur = -1;
    }
    if (sign == 0) {
      sign = cur;
    } else if (cur != sign) {
      return false;
    }
  }
  return true;
}


double Polygon::Perimeter() const {
  double perim = 0.0;
  size_t n = vertices_.size();
  for (size_t i = 0; i < n; i++) {
    perim += Distance(vertices_[i], vertices_[(i + 1) % n]);
  }
  return perim;
}

double Polygon::Area() const {
  double sum = 0.0;
  size_t n = vertices_.size();
  for (size_t i = 0; i < n; i++) {
    Point p1 = vertices_[i];
    Point p2 = vertices_[(i + 1) % n];
    sum += p1.x * p2.y - p2.x * p1.y;
  }
  return std::abs(sum) / 2.0;
}

bool Polygon::operator==(const Shape& another) const {
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if (other == nullptr) {
    return false;
  }
  return CheckSameVertices(vertices_, other->vertices_);
}

bool Polygon::IsCongruentTo(const Shape& another) const {
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if (other == nullptr) {
    return false;
  }
  return CheckPolygonsMatch(vertices_, other->vertices_, false);
}

bool Polygon::IsSimilarTo(const Shape& another) const {
  const Polygon* other = dynamic_cast<const Polygon*>(&another);
  if (other == nullptr) {
    return false;
  }
  return CheckPolygonsMatch(vertices_, other->vertices_, true);
}

bool Polygon::ContainsPoint(const Point& point) const {
  size_t n = vertices_.size();
  if (n < 3) {
    return false;
  }
  for (size_t i = 0; i < n; i++) {
    Point p1 = vertices_[i];
    Point p2 = vertices_[(i + 1) % n];
    Vector edge = p2 - p1;
    Vector to_pt = point - p1;
    double len = edge.Length();
    if (len < kGeomEps) {
      continue;
    }
    double proj = to_pt.Dot(edge) / len;
    if (proj >= -kGeomEps && proj <= len + kGeomEps) {
      double dist = std::abs(edge.Cross(to_pt)) / len;
      if (dist <= kGeomEps) {
        return true;
      }
    }
  }

  int hits = 0;
  for (size_t i = 0; i < n; i++) {
    Point p1 = vertices_[i];
    Point p2 = vertices_[(i + 1) % n];
    if ((p1.y > point.y) == (p2.y > point.y)) {
      continue;
    }
    double x_cross = p1.x + (point.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
    if (x_cross >= point.x - kGeomEps) {
      hits++;
    }
  }
  return (hits % 2) == 1;
}

void Polygon::Rotate(const Point& center, double angle) {
  for (size_t i = 0; i < vertices_.size(); i++) {
    vertices_[i] = RotatePoint(vertices_[i], center, angle);
  }
}

void Polygon::Reflect(const Point& center) {
  for (size_t i = 0; i < vertices_.size(); i++) {
    vertices_[i] = ReflectPoint(vertices_[i], center);
  }
}

void Polygon::Reflect(const Line& axis) {
  for (size_t i = 0; i < vertices_.size(); i++) {
    vertices_[i] = ReflectPoint(vertices_[i], axis);
  }
}

void Polygon::Scale(const Point& center, double coefficient) {
  for (size_t i = 0; i < vertices_.size(); i++) {
    vertices_[i] = ScalePoint(vertices_[i], center, coefficient);
  }
}
