/*
 * Copyright © 2026 CrownOS
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace task {

enum class layer_role {
    /// `TID:<task>#<package>/<component>`: belongs to a task window.
    task,
    /// The input method window, shown inside the focused task window.
    input_method,
    /// A toast, shown inside the focused task window above the input method.
    toast,
    /// Anything else SurfaceFlinger names: never shown.
    other,
};

struct layer_identity {
    layer_role role = layer_role::other;
    uint32_t task_id = 0;
    std::string package;
    std::string component;
};

/// What a SurfaceFlinger layer name says about where the layer belongs.
layer_identity identify_layer(std::string_view name);

/// True when the layer's own surface takes input. Task layers take input
/// through the root surface of their window. Android does not let toasts
/// take touches, so a tap on a toast goes to the task below it.
bool takes_own_input(layer_role role);

} // namespace task
