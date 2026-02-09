#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

/*

fuck you

*/

int main (int argc, char* argv[]) {

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *bitmapTex;
    SDL_Surface *bitmapSurface;

    bool done = false;

    int 
        height = 800,
        width = 600,
        windowFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_BORDERLESS;

    #ifdef __APPLE__
        windowFlags |= SDL_WINDOW_METAL;
    #endif

    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow(
        "le epic window",
        height,
        width,
        windowFlags
    );

    if (window == NULL) {

        SDL_LogError(
            SDL_LOG_CATEGORY_ERROR,
            "Could not create window: %s\n",
            SDL_GetError()
        );

        return 1;
    }

    renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    bitmapSurface = SDL_LoadBMP("src/images/dan-the.bmp");
    bitmapTex = SDL_CreateTextureFromSurface(renderer, bitmapSurface);
    SDL_DestroySurface(bitmapSurface);

    if (renderer == NULL) {

        SDL_LogError(
            SDL_LOG_CATEGORY_ERROR,
            "Could not create renderer: %s\n",
            SDL_GetError()
        );

        return 1;
    };


    while (!done) {

        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            };
        };

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, bitmapTex, NULL, NULL);
        SDL_RenderPresent(renderer);
    };

    SDL_DestroyTexture(bitmapTex);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    
    SDL_Quit();

    return 0;

}