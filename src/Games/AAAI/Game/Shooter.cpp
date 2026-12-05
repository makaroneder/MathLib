#include "Shooter.hpp"

Shooter::Shooter(void) : animation(), attackAnimation(), x(), y(), alive(false) {}
Shooter::Shooter(const MathLib::Video* animation, const MathLib::Video* attackAnimation, float x, float y) : animation(animation), attackAnimation(attackAnimation), x(x), y(y), alive(true) {}
bool Shooter::Equals(const Shooter& other) const {
    return x == other.x && y == other.y;
}
void Shooter::Draw(MathLib::Renderer& renderer, float offsetX, float offsetY) const {
    animation.Draw(renderer, x - offsetX, y - offsetY);
    attackAnimation.Draw(renderer, x - offsetX, y - offsetY);
}