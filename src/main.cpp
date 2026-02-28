#include <SDL3/SDL.h>
#include <stdio.h>
#include "scene.h"



int main(int argc, char* argv[]) {
    
    SDL_Init(SDL_INIT_VIDEO);
    int width = 800;
    int height = 450;   

    SDL_Window *windowObj = SDL_CreateWindow("SDL3 Example", width, height, 0);
    SDL_Renderer *rendererObj = SDL_CreateRenderer(windowObj, NULL);
    Scene scene(windowObj, rendererObj);
    
    
    while (scene.isRunning()) {
        
        scene.renderScene();

    }

    SDL_DestroyRenderer(rendererObj);
    SDL_DestroyWindow(windowObj);
    SDL_Quit();

    return 0;
}
