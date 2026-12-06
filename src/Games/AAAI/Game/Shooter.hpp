#ifndef Shooter_H
#define Shooter_H
#include <Image/Animation.hpp>

struct Shooter;
struct Shooter : MathLib::Comparable<Shooter> {
    MathLib::Animation animation;
    MathLib::Animation attackAnimation;
    float x;
    float y;
    bool alive;

    Shooter(void);
    Shooter(const MathLib::Video* animation, const MathLib::Video* attackAnimation, float x, float y);
    [[nodiscard]] virtual bool Equals(const Shooter& other) const override;
    void Draw(MathLib::Renderer& renderer, ssize_t cellSize, float offsetX, float offsetY) const;
};

#endif