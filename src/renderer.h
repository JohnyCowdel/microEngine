#pragma once

#include "object2d.h"
#include "object_creator.h"
#include <SDL3/SDL.h>
#include "math.h"

struct Color {
    Uint8 r, g, b, a;
};

class Renderer {
public:
    Renderer(SDL_Window *window, SDL_Renderer *renderer) : m_window(window), m_renderer(renderer) {
        startFrame();
    }

    SDL_Window* getWindow() const {
        return m_window;
    }
    SDL_Renderer* getRenderer() const {
        return m_renderer;
    }

    Vec2D toScreen(const Vec2D& vert) {
        return globToScreen(m_window, vert);
    }

    Vec2D toGlob(const Vec2D& vert) {
        return screenToGlob(m_window, vert);
    }

    static Vec2D globToScreen(SDL_Window *window, const Vec2D& vert) {
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        Vec2D transformedVert = vert;
        transformedVert.x += w / 2; // Center on screen
        transformedVert.y *= -1; // Flip Y axis
        transformedVert.y += h / 2;
        return transformedVert;
    }

    static Vec2D screenToGlob(SDL_Window *window,const Vec2D& vert) {
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        Vec2D transformedVert = vert;
        transformedVert.x -= w / 2; // Center on screen
        transformedVert.y -= h / 2;
        transformedVert.y *= -1; // Flip Y axis
        return transformedVert;
    }

    static Vec2D screenToGlobUnit(const Vec2D& vert) {
        Vec2D transformedVert = vert;
        transformedVert.y *= -1; // Flip Y axis
        return transformedVert;
    }

    void pause(int ms) {
        SDL_Delay(ms);
    }

    void startFrame() {
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 125); // Black
        SDL_RenderClear(m_renderer);
    }

    void endFrame() {
        SDL_RenderPresent(m_renderer);
    }

    Vec2D applyZoomOffset(const Vec2D& vert) {
        return vert * m_zoom + m_offset;
    }

    Vec2D unApplyZoomOffset(const Vec2D& vert) {
        return (vert - m_offset) * (1 / m_zoom);
    }

    void renderObjects(const std::vector<Object2D>& objects, const Color& color = {255, 255, 255, 255}) {
        for (const auto& obj : objects) {
            renderObject(obj, color);
        }
    }

    std::vector<Vec2D> transformVertices(const std::vector<Vec2D> &vertices) {
        std::vector<Vec2D> transformedVertices;
        for(auto & vert : vertices) {
            Vec2D transformed = applyZoomOffset(vert);// Apply zoom and offset
            transformedVertices.push_back(toScreen(transformed)); // Convert to screen coordinates
        }
        return transformedVertices;
    }

    void renderVerticies(const std::vector<Vec2D>& vertices, const Color& color = {255, 255, 255, 255}) {
        // Draw the object
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        auto transformedVertices = transformVertices(vertices);

        if (transformedVertices.size() > 1) {
            for (size_t i = 0; i < transformedVertices.size(); ++i) {
                const Vec2D& v1 = transformedVertices[i];
                const Vec2D& v2 = transformedVertices[(i + 1) % transformedVertices.size()];
                SDL_RenderLine(m_renderer, v1.x, v1.y, v2.x, v2.y);
            }
        }
    }

    void renderCircle(const Vec2D& center, float radius, const Color& color = {255, 255, 255, 255}) {
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        int segments = 36; // Number of segments to approximate the circle
        std::vector<Vec2D> circleVertices;
        for (int i = 0; i < segments; ++i) {
            float angle = (2.0f * 3.14159265f * i) / segments;
            circleVertices.push_back(Vec2D(center.x + radius * cosf(angle), center.y + radius * sinf(angle)));
        }
        renderVerticies(circleVertices, color);
    }

    void renderLine(const Vec2D& start, const Vec2D& end, const Color& color = {255, 255, 255, 255}) {
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        std::vector<Vec2D> lineVertices = {start, end};
        lineVertices = transformVertices(lineVertices);
        auto transformedStart = lineVertices[0];
        auto transformedEnd = lineVertices[1];
        SDL_RenderLine(m_renderer, transformedStart.x, transformedStart.y, transformedEnd.x, transformedEnd.y);
    }

    void setMousePosition(Vec2D& mousePos) {
        m_mousePos = unApplyZoomOffset(mousePos);
        renderPoint(m_mousePos); // Render a point at the mouse position
    }

    Vec2D getMousePosition() {
        return m_mousePos;
    }

    void renderPoint(const Vec2D& point, const Color& color = {255, 0, 0, 255}) {
        
        Vec2D xleft = point + Vec2D(-10, 0);
        Vec2D xright = point + Vec2D(10, 0);
        Vec2D yup = point + Vec2D(0, -10);
        Vec2D ydown = point + Vec2D(0, 10);

        renderLine(xleft, xright, color); // Draw a single point as a line from itself to itself
        renderLine(yup, ydown, color); // Draw a single point as a line from itself to itself
    }

    void renderObject(const Object2D& obj, const Color& color = {255, 255, 255, 255}) {
        // Draw the object
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        auto vertices = transformVertices(obj.getVerticesGlobal());

        if (vertices.size() > 1) {
            for (size_t i = 0; i < vertices.size(); ++i) {
                const Vec2D& v1 = vertices[i];
                const Vec2D& v2 = vertices[(i + 1) % vertices.size()];
                SDL_RenderLine(m_renderer, v1.x, v1.y, v2.x, v2.y);
            }
        }
    }

    void setZoom(float zoom) {
        m_zoom = log(1+exp(zoom));
    }

    void moveOffset(const Vec2D& delta) {
        m_offset = m_offset + delta * 2.0f;
    }

    void zoomIn(float amount) {
        setZoom(m_zoom + amount);
    }

    void zoomOut(float amount) {
        setZoom(m_zoom - amount);
    }

private:
    Vec2D m_mousePos;
    float m_zoom = 1.0f;
    Vec2D m_offset = Vec2D(0, 0);
    int m_width;
    int m_height;
    SDL_Window *m_window;
    SDL_Renderer *m_renderer;
};