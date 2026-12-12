#pragma once
#include <cmath>
#include <SDL3/SDL.h>

namespace physics {
    struct Circle {
        float cx {};
        float cy {};
        float speed_x {3};
        float speed_y {3};
        int radius {};

        void simulate(SDL_Window* window) {
            cx += speed_x;
            cy += speed_y;

            int w = 0, h = 0;
            if (SDL_GetWindowSize(window, &w, &h)) {
                if (cx + radius > w) {
                    cx = w - radius;
                    speed_x *= -1;
                }
                if (cx - radius < 0) {
                    cx = 0 + radius;
                    speed_x *= -1;
                }
                if (cy + radius > h) {
                    cy = h - radius;
                    speed_y *= -1;
                }
                if (cy - radius < 0) {
                    cy = 0 + radius;
                    speed_y *= -1;
                }
            }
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
}
