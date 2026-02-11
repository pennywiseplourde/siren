#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <INIH/ini.h>
#include <ARCH/config.h> // me personal header fer gittin' settin's
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

appConfig config; // Declared here so it's global

int getConfigWindowFlags(); // Function to compute the flags for the main window

int main (int argc, char* argv[]) {

    if (load_config("config.ini", &config) < 0) { // Check that config.ini is loaded
        printf("Failed to load config.ini");
        return 1;
    }

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *bitmapTex;
    SDL_Surface *bitmapSurface;

    bool done = false; // Declaring boolean for the main loop

    SDL_Init(SDL_INIT_VIDEO); // Initialize SDL Subsystems

    window = SDL_CreateWindow( // Create main window
        config.mainWindowTitle,
        config.mainWindowWidth,
        config.mainWindowHeight,
        getConfigWindowFlags()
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

int getConfigWindowFlags() {

    int windowFlags;
    windowFlags = config.mainWindowFullscreen ? SDL_WINDOW_FULLSCREEN : 0; // Checks if config wants a fullscreen window
    windowFlags |= config.mainWindowBorderless ? SDL_WINDOW_BORDERLESS : 0; // Checks if config wants a borderless window

    return windowFlags;
}