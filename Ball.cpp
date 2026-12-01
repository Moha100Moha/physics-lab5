#include "Ball.hpp"
#include <cmath>

Ball::Ball(const Point& center, const Velocity& velocity, const Color& color,
           double radius, bool isCollidable)
    : center_{center}, velocity_{velocity}, color_{color}, radius_{radius},
      isCollidable_{isCollidable} {}

/**
 * Задает скорость объекта
 * @param velocity новое значение скорости
 */
void Ball::setVelocity(const Velocity& velocity) {
    velocity_ = velocity;
}

/**
 * @return скорость объекта
 */
Velocity Ball::getVelocity() const {
    return velocity_;
}

/**
 * @brief Выполняет отрисовку объекта
 * @param painter контекст отрисовки
 */
void Ball::draw(Painter& painter) const {
    painter.draw(center_, radius_, color_);
}

/**
 * Задает координаты центра объекта
 * @param center новый центр объекта
 */
void Ball::setCenter(const Point& center) {
    center_ = center;
}

/**
 * @return центр объекта
 */
Point Ball::getCenter() const {
    return center_;
}

/**
 * @brief Возвращает радиус объекта
 */
double Ball::getRadius() const {
    return radius_;
}

/**
 * @brief Возвращает массу объекта
 * @details масса = объем шара: PI * radius^3 * 4 / 3
 */
double Ball::getMass() const {
    return M_PI * radius_ * radius_ * radius_ * 4. / 3.;
}

/**
 * @return true, если шар участвует в столкновениях
 */
bool Ball::isCollidable() const {
    return isCollidable_;
}
