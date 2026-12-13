#pragma once
#include "circle.hpp"

namespace physics {
    struct Spring {
        physics::Circle* node1 {};
        physics::Circle* node2 {};

        float stiffness {};
        float thickness {};
        float length {};

        Spring(
            Circle& node1, Circle& node2,
            float stiffness = 0.2f,
            float thickness = 1.0f,
            std::optional<float> length_override = std::nullopt
        ): node1(&node1), node2(&node2), stiffness(stiffness), thickness(thickness) {
            if (length_override) {
                length = *length_override;
            } else {
                length = std::hypot(node2.cx - node1.cx, node2.cy - node1.cy);
            }
        }

        void apply() {
            // force = stiffness * (current length - resting length)
        }
    };
}
