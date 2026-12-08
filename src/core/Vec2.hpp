/*
Author:  Vien Tran
Class:   ECE 4122
Last Date Modified: 12/06/2026
Description:
    2D float vector type shared by the whole simulation
*/

// Vec 2.hpp
// Tiny 2D float vector used by the whole simulation
// We used our own type (instead of sf::Vector2f) so the later never depends
// on SFML

#pragma once
#include <cmath> 

struct Vec2 {
    float x = 0.f;
    float y = 0.f;

    Vec2() = default;
    Vec2(float x_, float y_) : x(x_), y(y_) {}

    Vec2 operator+(const Vec2& o) const { return Vec2(x + o.x, y + o.y); }
    Vec2 operator-(const Vec2& o) const { return Vec2(x - o.x, y - o.y); }
    Vec2 operator*(float s) const { return Vec2(x * s, y * s); }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    bool operator==(const Vec2& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Vec2& o) const { return !(*this == o); }

    float lengthSq() const { return x * x + y * y; }
    float length() const { return std::sqrt(lengthSq()); }

    // Unit vector in the same direction (or (0,0) if vector is zero
    Vec2 normalized() const {
        float len = length(); 
        if (len < 1e-6) {
            return Vec2(); 
        }
        return Vec2(x / len, y / len);
    }
};

inline Vec2 operator*(float s, const Vec2& v) {
    return v*s; 
}

inline float dot (const Vec2& a, const Vec2& b) {
    return a.x * b.x + a.y * b.y; 
}

inline float distance(const Vec2& a, const Vec2& b) {
    return (a-b).length(); 
}

