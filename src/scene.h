#pragma once

#include "renderer.h"
#include "gui.h"
#include "object2d.h"
#include "event_handler.h"
#include <SDL3/SDL.h>

class Scene {
public:
    Scene(SDL_Window *window, SDL_Renderer *renderer) : 
    m_window(window),
    m_renderer(window, renderer), 
    gui(window, renderer)
    {
        Object2D square = ObjectCreator::createSquare(100, 100, 100);
        Object2D triangle = ObjectCreator::createTriangle(-100, 100, 100);
        Object2D pentagon = ObjectCreator::createNGon(100, -100, 50, 5);
        Object2D star = ObjectCreator::createStar(-100, -100, 50, 5);

        addObject(square);
        addObject(triangle);
        addObject(pentagon);
        addObject(star);

    }

    void addObject(const Object2D& obj) {
        m_objects.push_back(obj);
    }

    bool isRunning() const {
        return eventHandler.isRunning();
    }


    void renderScene(const Color& color = {255, 255, 255, 255}) {

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            eventHandler.pollEvents(event);
            gui.pollEvents(event);
        }

        m_renderer.startFrame();
        gui.newFrame();
        Vec2D mousePos = Renderer::screenToGlob(m_window, eventHandler.getMousePosition());
        Vec2D keyPos = eventHandler.getKeyPosition();
        float m = eventHandler.getScroll();

        gui.print(1,"Scroll: %f", m);
        gui.print(2,"Key Position: (%f, %f)", keyPos.x, keyPos.y);
        gui.print(4, "Mouse Position Glob: (%f, %f)", mousePos.x, mousePos.y);
        gui.print(3,"Mouse Position: (%f, %f)", mousePos.x, mousePos.y);
        m_renderer.renderObjects(m_objects, color);

        m_renderer.moveOffset(keyPos); // Move the view with WASD keys
        m_renderer.setZoom(m); // Zoom in/out with scroll
        m_renderer.renderPoint(Vec2D(0, 0)); // Render a point at the center
        m_renderer.setMousePosition(mousePos); // Render a point at the mouse position


        gui.render();
        m_renderer.endFrame();
    }

private:
    SDL_Window *m_window;
    EventHandler eventHandler;
    GUI gui;
    Renderer m_renderer;
    std::vector<Object2D> m_objects;
};