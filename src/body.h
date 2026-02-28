#pragma once
#include "object2d.h"


class Body {
public:
    Body(const Object2D& obj) : object(obj) {}

    
    std::vector<Vec2D> getVerticesGlobal() const {
        return object.getVerticesGlobal();
    }

private:
    Object2D object;
};
