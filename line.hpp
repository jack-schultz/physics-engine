#pragma once
#include <cmath>
#include <SDL3/SDL.h>

namespace physics {
    struct Line {
        SDL_FPoint a;
        SDL_FPoint b;
        SDL_FPoint normal;

        // constructor,
        // means dx, dy and len wont be stored so they wont waste memory
        Line(SDL_FPoint a, SDL_FPoint b) : a(a), b(b) {
            float dx = b.x - a.x;
            float dy = b.y - a.y;
            float len = std::sqrt(dx * dx + dy * dy);
            normal = {dy / len, -dx / len};
        }

        void draw(SDL_Renderer* renderer) const {
            SDL_RenderLine(renderer, a.x, a.y, b.x, b.y);
        }
    };
}