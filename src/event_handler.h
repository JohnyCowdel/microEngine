#pragma once

#include "SDL3/SDL.h"
#include "vec2d.h"
#include "renderer.h"


class EventHandler {
public:
    EventHandler() : running(true) {}

    void pollEvents(SDL_Event &event) {
        
        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }
        if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            scrolly += event.wheel.y;
            scrollx += event.wheel.x;
        }
        if (event.type == SDL_EVENT_KEY_DOWN) {
            switch(event.key.key) {
                case SDLK_ESCAPE:
                    running = false;
                    break;
                case SDLK_W:
                case SDLK_UP:
                    keyPos.y -= 1;
                    break;
                case SDLK_S:
                case SDLK_DOWN:
                    keyPos.y += 1;
                    break;
                case SDLK_A:
                case SDLK_LEFT:
                    keyPos.x -= 1;
                    break;
                case SDLK_D:
                case SDLK_RIGHT:
                    keyPos.x += 1;
                    break;
                default:
                    break;
            }
        }
        
    }

    bool isRunning() const {
        return running;
    }

    Vec2D getKeyPosition() {
        Vec2D rtn = keyPos.normalize(); // Normalize the key position to get a direction vector
        keyPos = Vec2D(0, 0); // Reset key position after reading
        return rtn; // Return a normalized direction vector
    }

    Vec2D getMousePosition() const {
        float x, y;
        SDL_GetMouseState(&x, &y);
        Vec2D mousePos(x, y);
        return mousePos;
    }

    float getScroll() const {
        return scrolly; // Vertical scroll delta
    }

private:
    Vec2D keyPos;
    float scrollx = 0, scrolly = 0;
    bool running;
    SDL_Event event;

private:
};