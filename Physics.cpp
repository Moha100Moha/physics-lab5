#include "Physics.h"
#include <algorithm>
#include <iterator>

double dot(const Point& lhs, const Point& rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

Physics::Physics(double timePerTick) : timePerTick{timePerTick} {}

void Physics::setWorldBox(const Point& topLeft, const Point& bottomRight) {
    this->topLeft = topLeft;
    this->bottomRight = bottomRight;
}

void Physics::update(std::vector<Ball>& balls, std::vector<Dust>& dusts,
                     const size_t ticks) const {

    for (size_t i = 0; i < ticks; ++i) {
        move(balls);
        collideWithBox(balls);
        collideBalls(balls, dusts);
        updateDust(dusts);
    }
}

void Physics::collideBalls(std::vector<Ball>& balls,
                           std::vector<Dust>& dusts) const {
    for (auto a = balls.begin(); a != balls.end(); ++a) {
        for (auto b = std::next(a); b != balls.end(); ++b) {
            // Если хотя бы один из шаров "призрак" - они проходят
            // друг сквозь друга, столкновение не обрабатываем
            if (!a->isCollidable() || !b->isCollidable()) {
                continue;
            }

            const double distanceBetweenCenters2 =
                distance2(a->getCenter(), b->getCenter());
            const double collisionDistance = a->getRadius() + b->getRadius();
            const double collisionDistance2 =
                collisionDistance * collisionDistance;

            if (distanceBetweenCenters2 < collisionDistance2) {
                processCollision(*a, *b, distanceBetweenCenters2, dusts);
            }
        }
    }
}

void Physics::collideWithBox(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        // Шар с isCollidable == false не отскакивает и от границы мира
        if (!ball.isCollidable()) {
            continue;
        }

        const Point p = ball.getCenter();
        const double r = ball.getRadius();
        // определяет, находится ли v в диапазоне (lo, hi) (не включая границы)
        auto isOutOfRange = [](double v, double lo, double hi) {
            return v < lo || v > hi;
        };

        if (isOutOfRange(p.x, topLeft.x + r, bottomRight.x - r)) {
            Point vector = ball.getVelocity().vector();
            vector.x = -vector.x;
            ball.setVelocity(vector);
        } else if (isOutOfRange(p.y, topLeft.y + r, bottomRight.y - r)) {
            Point vector = ball.getVelocity().vector();
            vector.y = -vector.y;
            ball.setVelocity(vector);
        }
    }
}

void Physics::move(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        Point newPos =
            ball.getCenter() + ball.getVelocity().vector() * timePerTick;
        ball.setCenter(newPos);
    }
}

void Physics::processCollision(Ball& a, Ball& b,
                               double distanceBetweenCenters2,
                               std::vector<Dust>& dusts) const {
    // нормированный вектор столкновения
    const Point normal =
        (b.getCenter() - a.getCenter()) / std::sqrt(distanceBetweenCenters2);

    // получаем скорость в векторном виде
    const Point aV = a.getVelocity().vector();
    const Point bV = b.getVelocity().vector();

    // коэффициент p учитывает скорость обоих мячей
    const double p =
        2 * (dot(aV, normal) - dot(bV, normal)) / (a.getMass() + b.getMass());

    // задаем новые скорости мячей после столкновения
    a.setVelocity(Velocity(aV - normal * p * a.getMass()));
    b.setVelocity(Velocity(bV + normal * p * b.getMass()));

    // Визуальный эффект: облачко частиц в точке касания шаров.
    // p > 0 значит, что шары сближались, т.е. это настоящий удар, а не
    // "прилипшие" друг к другу шары, которые перекрываются несколько тиков
    if (p > 0.) {
        const Point contact = a.getCenter() + normal * a.getRadius();
        dusts.emplace_back(contact, Color(1., 0.5, 0.1));
    }
}

void Physics::updateDust(std::vector<Dust>& dusts) const {
    for (Dust& dust : dusts) {
        dust.update(timePerTick);
    }
    // Удаляем облачка, время показа которых закончилось
    dusts.erase(std::remove_if(dusts.begin(), dusts.end(),
                               [](const Dust& d) { return !d.isAlive(); }),
                dusts.end());
}
