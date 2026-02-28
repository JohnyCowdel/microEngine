#pragma once

#include <stdio.h>
#include "vec2d.h"
#include <vector>

struct idxVert
{
    Vec2D vert;
    int index;
};


class Object2D {
public:
    
    Object2D(float x = 0.0f, float y = 0.0f, float rotation = 0.0f, const std::vector<idxVert>& vertices = {})
        : position(x, y), rotation(rotation)
    {
        for(const auto& iv : vertices) {
            float dist = iv.vert.length();
            if (dist > m_radius) {
                m_radius = dist;
            }
            this->vertices.push_back(iv);
        }
    }

    bool isInsideBoundary(const Object2D& other) const {
        return distanceFromBoundary(other) < 0;
    }

    bool isInsideBoundary(const Vec2D& point) const {
        return distanceFromBoundary(point) < 0;
    }

    float distanceFromBoundary(const Object2D& other) const {
        float distance = (position - other.position).length();
        return distance - (m_radius + other.m_radius);
    }

    float distanceFromBoundary(const Vec2D& point) const {
        float distance = (position - point).length();
        return distance - m_radius;
    }

    bool isInside(const Vec2D& point) const {
        // Implementing the ray-casting algorithm to determine if the point is inside the polygon
        std::vector<Vec2D> globalVertices = getVerticesGlobal();
        int count = 0;
        size_t n = globalVertices.size();
        for (size_t i = 0; i < n; ++i) {
            Vec2D v1 = globalVertices[i];
            Vec2D v2 = globalVertices[(i + 1) % n];
            if ((v1.y > point.y) != (v2.y > point.y) &&
                (point.x < (v2.x - v1.x) * (point.y - v1.y) / (v2.y - v1.y) + v1.x)) {
                count++;
            }
        }
        return count % 2 == 1; // Point is inside if count is odd
    }

    void move(const Vec2D& delta) {
        position = position + delta;
    }

    void rotate(float deltaRadians) {
        rotation += deltaRadians;
    }

    void turn(float newRotation) {
        rotation = newRotation;
    }

    void place(const Vec2D& newPosition) {
        position = newPosition;
    }

    std::vector<Vec2D> getVerticesGlobal() const {
        std::vector<Vec2D> globalVertices;
        for (const auto& iv : vertices) {
            Vec2D rotatedVert = iv.vert.rotate(rotation);
            globalVertices.push_back(position + rotatedVert);
        }
        return globalVertices;
    }

private:
    
    float m_radius = 0.0f; // Maximum distance from the center to any vertex, used for bounding circle
    std::vector<idxVert> vertices;
    Vec2D position;
    float rotation; // In radians
    
};