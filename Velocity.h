#pragma once
#include "Point.h"
#include <cmath>
#include <istream>

class Velocity {
  public:
    inline Velocity() = default;

    // Скорость по модулю abs и углу angle (в радианах)
    inline Velocity(double abs, double angle) {
        const double x = std::cos(angle);
        const double y = std::sin(angle);
        vec = Point{x, y} * abs;
    }

    inline Velocity(const Point& vector) {
        setVector(vector);
    }

    inline void setVector(const Point& vector) {
        vec = vector;
    }

    inline Point vector() const {
        return vec;
    }

  private:
    Point vec;
};

// Чтение скорости из потока: два числа "vx vy"
inline std::istream& operator>>(std::istream& stream, Velocity& velocity) {
    Point vector;
    if (stream >> vector) {
        velocity.setVector(vector);
    }
    return stream;
}
