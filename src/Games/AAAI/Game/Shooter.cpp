#include "Shooter.hpp"

Shooter::Shooter(void) : animation(), attackAnimation(), x(), y(), alive(false) {}
Shooter::Shooter(const MathLib::Video* animation, const MathLib::Video* attackAnimation, float x, float y) : animation(animation), attackAnimation(attackAnimation), x(x), y(y), alive(true) {}
bool Shooter::Equals(const Shooter& other) const {
    return x == other.x && y == other.y;
}
void Shooter::Draw(MathLib::Renderer& renderer, ssize_t cellSize, float offsetX, float offsetY) const {
    const ssize_t dx = x - offsetX + animation.GetWidth() / 2;
    const ssize_t dy = y - offsetY + cellSize - animation.GetHeight() / 2;
    animation.Draw(renderer, dx, dy);
    attackAnimation.Draw(renderer, dx, dy);
}