#pragma once

#include "object2d.h"
#include "vec2d.h"
#include <stdio.h>

class ObjectCreator {
public:
    static Object2D createSquare(float x, float y, float size) {
        std::vector<idxVert> vertices = {
            {{-size / 2, -size / 2}, 0},
            {{ size / 2, -size / 2}, 1},
            {{ size / 2,  size / 2}, 2},
            {{-size / 2,  size / 2}, 3}
        };
        return Object2D(x, y, 0.0f, vertices);
    }

    static Object2D createTriangle(float x, float y, float size) {
        std::vector<idxVert> vertices = {
            {{0, -size / 2}, 0},
            {{size / 2, size / 2}, 1},
            {{-size / 2, size / 2}, 2}
        };
        return Object2D(x, y, 0.0f, vertices);
    }

    static Object2D createNGon(float x, float y, float size, int sides) {
        std::vector<idxVert> vertices;
        for (int i = 0; i < sides; ++i) {
            float angle = (2.0f * 3.14159265f * i) / sides;
            vertices.push_back({{size * cosf(angle), size * sinf(angle)}, i});
        }
        return Object2D(x, y, 0.0f, vertices);
    }

    static Object2D createStar(float x, float y, float size, int points) {
        std::vector<idxVert> vertices;
        for (int i = 0; i < points * 2; ++i) {
            float angle = (3.14159265f * i) / points;
            float radius = (i % 2 == 0) ? size : size / 2;
            vertices.push_back({{radius * cosf(angle), radius * sinf(angle)}, i});
        }
        return Object2D(x, y, 0.0f, vertices);
    }

    static Object2D createRandomShape(float x, float y, float size, int vertexCount) {
        std::vector<idxVert> vertices;
        for (int i = 0; i < vertexCount; ++i) {
            float angle = (2.0f * 3.14159265f * i) / vertexCount;
            float radius = size * (0.5f + static_cast<float>(rand()) / RAND_MAX);
            vertices.push_back({{radius * cosf(angle), radius * sinf(angle)}, i});
        }
        return Object2D(x, y, 0.0f, vertices);
    }
};
