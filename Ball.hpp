#pragma once
#include "Color.h"
#include "Painter.h"
#include "Point.h"
#include "Velocity.h"

class Ball {
  public:
    // Новый конструктор: удобно создавать шар из данных файла
    Ball(const Point& center, const Velocity& velocity, const Color& color,
         double radius, bool isCollidable);

    // Согласованный интерфейс (НЕ менять)
    void setVelocity(const Velocity& velocity);
    Velocity getVelocity() const;
    void draw(Painter& painter) const;
    void setCenter(const Point& center);
    Point getCenter() const;
    double getRadius() const;
    double getMass() const;

    // Новый метод: участвует ли шар в столкновениях
    bool isCollidable() const;

  private:
    Point center_;
    Velocity velocity_;
    Color color_;
    double radius_;
    bool isCollidable_;
};
