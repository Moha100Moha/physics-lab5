#include "Dust.h"
#include "Velocity.h"
#include <cmath>
#include <random>

namespace {
    constexpr int particlesCount = 12;
    constexpr double dustLifeTime = 0.6;   // секунд
    constexpr double minSpeed = 200.;      // единиц мира в секунду
    constexpr double maxSpeed = 700.;
    constexpr double particleRadius = 20.; // единиц мира
    constexpr double twoPi = 6.283185307179586;
} // namespace

Dust::Dust(const Point& center, const Color& color)
    : color_{color}, lifeTime_{dustLifeTime}, timeLeft_{dustLifeTime} {
    static std::mt19937 generator{std::random_device{}()};
    std::uniform_real_distribution<double> angle(0., twoPi);
    std::uniform_real_distribution<double> speed(minSpeed, maxSpeed);

    particles_.reserve(particlesCount);
    for (int i = 0; i < particlesCount; ++i) {
        const Velocity v(speed(generator), angle(generator));
        particles_.push_back(Particle{center, v.vector()});
    }
}

void Dust::update(double dt) {
    for (Particle& p : particles_) {
        p.position = p.position + p.velocity * dt;
    }
    timeLeft_ -= dt;
}

bool Dust::isAlive() const {
    return timeLeft_ > 0.;
}

void Dust::draw(Painter& painter) const {
    // частицы постепенно уменьшаются и исчезают
    const double radius = particleRadius * (timeLeft_ / lifeTime_);
    for (const Particle& p : particles_) {
        painter.draw(p.position, radius, color_);
    }
}
