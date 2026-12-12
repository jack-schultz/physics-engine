#pragma once
#include <cmath>
#include <vector>
#include <SDL3/SDL.h>

namespace physics {
    inline float dot(SDL_FPoint a, SDL_FPoint b) {
        return a.x * b.x + a.y * b.y;
    }

    struct Circle {
        float cx {};
        float cy {};
        float speed_x {300};
        float speed_y {300};
        int radius {};

        float left()   const { return cx - radius; }
        float right()  const { return cx + radius; }
        float top()    const { return cy - radius; }
        float bottom() const { return cy + radius; }
        void set_left(  float x) { cx = x + radius; }
        void set_right( float x) { cx = x - radius; }
        void set_top(   float y) { cy = y + radius; }
        void set_bottom(float y) { cy = y - radius; }

        void simulate(std::vector<SDL_FPoint> line, float dt) {
            cx += speed_x * dt;
            cy += speed_y * dt;

            // get normal from points
            SDL_FPoint a = line[0];
            SDL_FPoint b = line[1];
            SDL_FPoint d {.x = b.x - a.x, .y = b.y - a.y};
            d = {d.x / sqrt(d.x*d.x + d.y*d.y), d.y / sqrt(d.x*d.x + d.y*d.y)};
            SDL_FPoint normal = {d.y, -d.x};

            // collisions only need a point on the line and the line's normal
            collide_line(a, normal);
        }

        void collide_line(SDL_FPoint point, SDL_FPoint normal) {
            // dot product gives distance to line
            float dist = dot({cx - point.x, cy - point.y}, normal);
            if (dist < radius) {
                // calc and rectify overlap
                float overlap = radius - dist;
                cx += overlap * normal.x;
                cy += overlap * normal.y;

                // vel_along_normal is vel towards the line, along the normal vector
                float vel_along_normal = dot({speed_x, speed_y}, normal);
                // vn < 0 means moving toward line
                // vn > 0 means moving away from like
                // vn == 0 means moving parallel
                if (vel_along_normal < 0) {
                    speed_x += 2 * vel_along_normal * -normal.x;
                    speed_y += 2 * vel_along_normal * -normal.y;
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
