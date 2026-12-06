// Map.hpp 


#pragma once
#include "core/Vec2.hpp"
#include <random>

class Map {
    public:
        Map(float width, float height);

        float width() const {
            return width_;
        }

        float height() const {
            return height_;
        }

        bool contains(const Vec2& p) const; 
    
        Vec2 clamp(const Vec2& p, float radius) const; 

        Vec2 randomFreePoint(std::mt19937& rng, float margin) const;
        
    private:
        float width_;
        float height_; 
};


