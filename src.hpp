// Implementation for Problem 121 - Complex (src.hpp)
// Only allowed headers
#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

namespace sjtu {

class divided_by_zero final : public std::exception {
 public:
  divided_by_zero() = default;
  ~divided_by_zero() override = default;
  const char *what() const noexcept override { return "complex divided by zero!"; }
};

inline int sign(double x) {
  const double eps = 1e-6;
  return (x > eps) - (x < -eps);
}

class complex {
 private:
  double a, b;  // a + bi

 public:
  // Constructors
  complex() : a(0.0), b(0.0) {}
  complex(double a_) : a(a_), b(0.0) {}
  complex(double a_, double b_) : a(a_), b(b_) {}

  // Accessors
  double &real() { return a; }
  double &imag() { return b; }

  // Unary operators
  complex operator-() const { return complex(-a, -b); }
  complex operator~() const { return complex(a, -b); }

  // Binary arithmetic operators
  complex operator+(const complex &rhs) const { return complex(a + rhs.a, b + rhs.b); }
  complex operator-(const complex &rhs) const { return complex(a - rhs.a, b - rhs.b); }
  complex operator*(const complex &rhs) const {
    // (a+bi)*(c+di) = (ac - bd) + (ad + bc)i
    double c = rhs.a, d = rhs.b;
    return complex(a * c - b * d, a * d + b * c);
  }
  complex operator/(const complex &rhs) const {
    double c = rhs.a, d = rhs.b;
    if (sign(c) == 0 && sign(d) == 0) throw divided_by_zero();
    double denom = c * c + d * d;
    double real_part = (a * c + b * d) / denom;
    double imag_part = (b * c - a * d) / denom;
    return complex(real_part, imag_part);
  }

  // Compound assignments
  complex &operator+=(const complex &rhs) {
    a += rhs.a;
    b += rhs.b;
    return *this;
    }
  complex &operator-=(const complex &rhs) {
    a -= rhs.a;
    b -= rhs.b;
    return *this;
  }
  complex &operator*=(const complex &rhs) {
    double c = rhs.a, d = rhs.b;
    double na = a * c - b * d;
    double nb = a * d + b * c;
    a = na;
    b = nb;
    return *this;
  }
  complex &operator/=(const complex &rhs) {
    double c = rhs.a, d = rhs.b;
    if (sign(c) == 0 && sign(d) == 0) throw divided_by_zero();
    double denom = c * c + d * d;
    double na = (a * c + b * d) / denom;
    double nb = (b * c - a * d) / denom;
    a = na;
    b = nb;
    return *this;
  }

  // Equality with tolerance on both parts
  bool operator==(const complex &rhs) const { return sign(a - rhs.a) == 0 && sign(b - rhs.b) == 0; }

  // Conversion to bool
  explicit operator bool() const { return !(sign(a) == 0 && sign(b) == 0); }

  // Output
  friend std::ostream &operator<<(std::ostream &os, const complex &x) {
    const double eps = 1e-6;
    double rr = (std::fabs(x.a) < eps) ? 0.0 : x.a;
    double ii = (std::fabs(x.b) < eps) ? 0.0 : x.b;
    os << std::fixed << std::setprecision(6) << rr;
    os << (ii < 0 ? "-" : "+");
    os << std::fixed << std::setprecision(6) << std::fabs(ii) << 'i';
    return os;
  }
};

}  // namespace sjtu

