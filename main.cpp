#include <SDL3/SDL.h>
#include "circle.hpp"

int main() {
    // Create 2 null pointers which are given to the function to be filled in
    // It is done this way as C++ cannot return multiple variables
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int success = SDL_CreateWindowAndRenderer("Physics Engine", 800, 600, 0, &window, &renderer);
    if (!success) {
        SDL_Log("Window/renderer creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1); // Enables vsync to prevent screen tearing

    physics::Circle circle {.cx=200, .cy=200, .radius=30};
    std::vector<physics::Line> lines {
        {
            {800-1, 0},
            {0, 0},
        },
        {
            {0, 600-1},
            {800-1, 600-1},
        },
        {
            {0, 0},
            {0, 600-1},
        },
        {
            {800-1, 600-1},
            {800-1, 0},
        },
        {
            {400, 300},
            {800-1, 0},
        }
    };

    Uint64 last = SDL_GetTicksNS();
    bool running = true;
    while (running) {
        // ========= EVENTS ==========
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
                running = false;
            }
        }

        // ========= DELTA TIME ==========
        // Calculate dt from now vs last values
        Uint64 now = SDL_GetTicksNS();
        float dt = (now - last) / 1e9f;
        dt = std::min(dt, 1.0f / 30.0f);
        last = now;

        // ========= INPUTS ==========
        // const bool* keys = SDL_GetKeyboardState(nullptr);
        // if (keys[SDL_SCANCODE_LEFT]) {
        //     block.x -= speed * dt;
        // }

        // ========= SIMULATE ==========
        circle.simulate(lines, dt);

        // ========= RENDER ==========
        // Clear canvas
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 220, 80, 60, 255);

        // Render here
        circle.draw(renderer);
        for (const physics::Line& line : lines) {
            line.draw(renderer);
        }

        // Present canvas to screen
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
