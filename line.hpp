#pragma once
#include <cmath>
#include <SDL3/SDL.h>

namespace physics {
    struct Line {
        SDL_FPoint a;
        SDL_FPoint b;
        SDL_FPoint normal;
        SDL_FPoint direction;
        float length;

        // constructor,
        // means dx, dy and len wont be stored so they wont waste memory
        Line(SDL_FPoint a, SDL_FPoint b) : a(a), b(b) {
            // d = √(x2 - x1)2 + (y2 - y1)2
            float dx = b.x - a.x;
            float dy = b.y - a.y;
            length = std::sqrt(dx * dx + dy * dy);
            normal = {dy / length, -dx / length};
            direction = {-normal.y, normal.x};
        }

        void draw(SDL_Renderer* renderer) const {
            SDL_RenderLine(renderer, a.x, a.y, b.x, b.y);
        }
    };
}