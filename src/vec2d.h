#pragma once

#include <stdio.h>
#include <math.h>

class Vec2D {
public:
    float x, y;

    Vec2D(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}

    Vec2D& operator=(const Vec2D& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
        }
        return *this;
    }

    Vec2D operator+(const Vec2D& other) const {
        return Vec2D(x + other.x, y + other.y);
    }

    Vec2D operator-(const Vec2D& other) const {
        return Vec2D(x - other.x, y - other.y);
    }

    Vec2D operator*(float scalar) const {
        return Vec2D(x * scalar, y * scalar);
    }

    Vec2D rotate(float radians) const {
        float cosA = cosf(radians);
        float sinA = sinf(radians);
        return Vec2D(x * cosA - y * sinA, x * sinA + y * cosA);
    }

    Vec2D normalize() const {
        Vec2D a,b,c;
        c = a * 1.05f;
        float length = sqrtf(x * x + y * y);
        if (length == 0) return Vec2D(0, 0);
        return Vec2D(x / length, y / length);
    }

    float length() const {
        return sqrtf(x * x + y * y);
    }

    float getAngle() const {
        return atan2f(y, x);
    }

    float dot(const Vec2D& other) const {
        return x * other.x + y * other.y;
    }
};