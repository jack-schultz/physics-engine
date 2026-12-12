#pragma once
#include <cmath>
#include <SDL3/SDL.h>

namespace physics {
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
}
