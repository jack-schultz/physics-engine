#pragma once
#include <cmath>
#include <iostream>
#include <vector>
#include <SDL3/SDL.h>
#include "line.hpp"
#include "math.hpp"

namespace physics {
    struct Circle {
        float cx {};
        float cy {};
        int radius {};
        float speed_x {300};
        float speed_y {300};
        float restitution {1}; // 0 = slime,       1 = bouncy ball
        float friction    {0}; // 0 = no friction, 1 = max friction

        float left()   const { return cx - radius; }
        float right()  const { return cx + radius; }
        float top()    const { return cy - radius; }
        float bottom() const { return cy + radius; }
        void set_left(  float x) { cx = x + radius; }
        void set_right( float x) { cx = x - radius; }
        void set_top(   float y) { cy = y + radius; }
        void set_bottom(float y) { cy = y - radius; }

        void simulate(std::vector<physics::Line> lines, float dt) {
            cx += speed_x * dt;
            cy += speed_y * dt;

            // collide w all lines
            for (int i = 0; i < (int)lines.size(); i++) {
                collide_line(lines[i]);
            }
        }

        void collide_line(physics::Line line) {
            // dot product gives distance to line
            float dist_to_line = dot({cx - line.a.x, cy - line.a.y}, line.normal);
            float dist_along_line = dot({cx - line.a.x, cy - line.a.y}, line.direction);

            // point the normal towards side of circle
            SDL_FPoint normal = line.normal;
            if (dist_to_line < 0) {
                normal = {-normal.x, -normal.y};
                dist_to_line = -dist_to_line;
            }

            // if colliding w line
            if (
                dist_to_line <  radius && // if circle is within radius distance from either side
                dist_to_line > -radius &&
                0 < dist_along_line &&    // if circle is within length of line
                dist_along_line < line.length
            ) {
                float speed_along_normal = dot({speed_x, speed_y}, normal);
                float speed_parallel = dot({speed_x, speed_y}, line.direction);

                // calc and rectify overlap
                float overlap = radius - dist_to_line;
                cx += overlap * normal.x;
                cy += overlap * normal.y;

                speed_along_normal  *= -restitution; // reverse and scale the bounce
                speed_parallel *= 1 - friction; // slow the slide speed

                // recombine
                speed_x = speed_along_normal * normal.x + speed_parallel * line.direction.x;
                speed_y = speed_along_normal * normal.y + speed_parallel * line.direction.y;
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
