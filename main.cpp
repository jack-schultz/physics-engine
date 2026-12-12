#include <cmath>
#include <vector>
#include <SDL3/SDL.h>


struct Circle {
    float cx {};
    float cy {};
    float speed_x {1};
    float speed_y {1};
    int radius {};

    void simulate() {
        cx += speed_x;
        cy += speed_y;
    }

    void draw(SDL_Renderer* renderer) const {
        // iterates over every y pixel from bottom to top (one per horizontal line)
        for (int dy = -radius; dy <= radius; ++dy) {
            // y^2 + x^2 = r^2 cuz pythag (we want x, we have y & r)
            // half_width = sqrt(r^2 - dy^2)
            float half_width = std::sqrt(radius * radius - dy * dy);
            SDL_RenderLine(renderer, cx - half_width, cy + dy, cx + half_width, cy + dy);
        }
    }
};

int main() {
    // Create 2 null pointers which are given to the function to be filled in
    // It is done this way as C++ cannot return multiple variables
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    int success = SDL_CreateWindowAndRenderer("Physics", 800, 600, 0, &window, &renderer);
    if (!success) {
        SDL_Log("Window/renderer creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1); // Enables vsync to prevent screen tearing

    Circle circle {.cx=50, .cy=50, .radius=30};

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
        last = now;

        // ========= INPUTS ==========
        // const bool* keys = SDL_GetKeyboardState(nullptr);
        // if (keys[SDL_SCANCODE_LEFT]) {
        //     block.x -= speed * dt;
        // }

        // ========= SIMULATE ==========
        circle.simulate();

        // ========= RENDER ==========
        // Clear canvas
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 220, 80, 60, 255);

        // Render here
        circle.draw(renderer);

        // Present canvas to screen
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
