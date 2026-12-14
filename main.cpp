#include <SDL3/SDL.h>
#include "circle.hpp"
#include "line.hpp"
#include "spring.hpp"
#include <vector>
#include <memory>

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

    std::vector<std::unique_ptr<physics::Circle>> circles;
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {100, 100, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {200, 100, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {100, 200, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {200, 200, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {400, 100, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {500, 100, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {400, 200, 10}));
    circles.push_back(std::make_unique<physics::Circle>(physics::Circle {500, 200, 10}));

    std::vector<physics::Spring> springs {
        {
            *circles[0], *circles[1]
        },
        {
            *circles[1], *circles[2]
        },
        {
            *circles[2], *circles[3]
        },
        {
            *circles[3], *circles[0]
        },
        {
            *circles[2], *circles[0]
        },
        {
            *circles[3], *circles[1]
        },

        {
            *circles[3], *circles[4]
        },
        {
            *circles[1], *circles[6]
        },
        {
            *circles[3], *circles[6]
        },
        {
            *circles[1], *circles[4]
        },

        {
            *circles[4], *circles[5]
        },
        {
            *circles[5], *circles[6]
        },
        {
            *circles[6], *circles[7]
        },
        {
            *circles[7], *circles[4]
        },
        {
            *circles[6], *circles[4]
        },
        {
            *circles[7], *circles[5]
        },
    };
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
            {400, 450},
            {0, 300},
        }
    };

    float accumulator = 0; // time since last frame for physics to process
    const float dt_physics = 1.0f / (60.0f * 4.0f); // at 60fps this is ~4 steps per frame
    bool paused = false;

    Uint64 last = SDL_GetTicksNS();
    bool running = true;
    while (running) {
        // ========= EVENTS ==========
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                } else
                if (event.key.key == SDLK_0) {
                    if (paused) {
                        paused = false;
                    } else {
                        paused = true;
                    }
                }
            } else
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (event.button.button == 1) { // left click
                    circles.push_back(
                        std::make_unique<physics::Circle>(
                            physics::Circle {event.button.x, event.button.y, 10}
                        )
                    );
                } else
                if (event.button.button == 3) { // right click

                }
            }
        }

        // ========= DELTA TIME ==========
        // Calculate dt from now vs last values
        Uint64 now = SDL_GetTicksNS();
        float dt_frame = (now - last) / 1e9f;
        dt_frame = std::min(dt_frame, 1.0f / 30.0f);
        last = now;

        // ========= SIMULATE ==========
        // compute in the time since last frame
        ;
        if (!paused) {
            accumulator += dt_frame;
        }
        while (accumulator >= dt_physics) {
            // move circles
            for (int i=0; i < circles.size(); i++) {
                circles[i]->move(dt_physics);
            }
            // apply spring forces
            for (int i = 0; i < springs.size(); i++) {
                springs[i].apply(dt_physics);
            }
            // collide w all circles
            for (int i = 0; i < circles.size(); i++) {
                for (int j = i + 1; j < circles.size(); j++) {
                    circles[i]->collide_circle(*circles[j]);
                }
            }
            // collide w all lines
            for (int i = 0; i < circles.size(); i++) {
                for (int j = 0; j < lines.size(); j++) {
                    circles[i]->collide_line(lines[j]);
                }
            }
            accumulator -= dt_physics;
        }

        // ========= RENDER ==========
        // Clear canvas
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 220, 80, 60, 255);

        // Render here
        for (int i=0; i < circles.size(); i++) {
            circles[i]->draw(renderer);
        }
        for (int i=0; i < lines.size(); i++) {
            lines[i].draw(renderer);
        }
        for (int i=0; i < springs.size(); i++) {
            springs[i].draw(renderer);
        }

        // Present canvas to screen
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
