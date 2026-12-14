#pragma once
#include "circle.hpp"
#include <cmath>
#include <optional>

namespace physics {
    struct Spring {
        physics::Circle* node1 {};
        physics::Circle* node2 {};

        float stiffness {};
        float thickness {};
        float length {};

        Spring(
            Circle& node1, Circle& node2,
            float stiffness = 600.0f,
            float thickness = 1.0f,
            std::optional<float> length_override = std::nullopt
        ): node1(&node1), node2(&node2), stiffness(stiffness), thickness(thickness) {
            if (length_override) {
                length = *length_override;
            } else {
                length = std::hypot(node2.cx - node1.cx, node2.cy - node1.cy);
            }
        }

        void apply(float dt) {
            float dist_x = (node1->cx + node1->vel_x * dt) - (node2->cx + node2->vel_x * dt);
            float dist_y = (node1->cy + node1->vel_y * dt) - (node2->cy + node2->vel_y * dt);
            float dist = std::hypot(dist_x, dist_y);

            // Hooke's law: F = k * stretch
            // (1 - length/dist) * dist_x is the x part of the stretch
            float change = stiffness * (1 - length / dist) * dt;
            node1->vel_x -= dist_x * change;
            node1->vel_y -= dist_y * change;
            node2->vel_x += dist_x * change;
            node2->vel_y += dist_y * change;
        }

        void draw(SDL_Renderer* renderer) {
            SDL_RenderLine(renderer, node1->cx, node1->cy, node2->cx, node2->cy);
        }
    };
}
