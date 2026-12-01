#pragma once
#include "Color.h"
#include "Painter.h"
#include "Point.h"
#include <vector>

/**
 * Облачко маленьких частиц, которое появляется в месте столкновения
 * шаров и исчезает через небольшое время. Только визуальный эффект:
 * на физику не влияет.
 */
class Dust {
  public:
    Dust(const Point& center, const Color& color);

    // Сдвигает частицы и уменьшает оставшееся время жизни на dt секунд
    void update(double dt);
    // true, пока облачко ещё нужно показывать
    bool isAlive() const;
    void draw(Painter& painter) const;

  private:
    struct Particle {
        Point position;
        Point velocity;
    };

    std::vector<Particle> particles_;
    Color color_;
    double lifeTime_;
    double timeLeft_;
};
