// Map.cpp

#include "sim/Map.hpp"

#include <algorithm>

Map::Map(float width, float height) : width_(width), height_(height) {}

bool Map::contains(const Vec2& p) const
{
    return p.x >= 0.f && p.x <= width_ && p.y >= 0.f && p.y <= height_;
}

Vec2 Map::clamp(const Vec2& p, float radius) const
{
    return Vec2(std::clamp(p.x, radius, width_ - radius),
                std::clamp(p.y, radius, height_ - radius));
}

Vec2 Map::randomFreePoint(std::mt19937& rng, float margin) const
{
    std::uniform_real_distribution<float> dx(margin, width_ - margin);
    std::uniform_real_distribution<float> dy(margin, height_ - margin);
    float x = dx(rng);
    float y = dy(rng);
    return Vec2(x, y);
}
