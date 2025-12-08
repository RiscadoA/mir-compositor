/**
Copyright (C) 2025  Ricardo Antunes

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
**/

#include <miral/append_event_filter.h>
#include <miral/configuration_option.h>
#include <miral/custom_renderer.h>
#include <miral/decorations.h>
#include <miral/display_configuration_option.h>
#include <miral/external_client.h>
#include <miral/minimal_window_manager.h>
#include <miral/output.h>
#include <miral/runner.h>
#include <miral/set_window_management_policy.h>
#include <miral/toolkit_event.h>

#include <mir/input/input_device.h>

#include "renderer_3d.h"
#include "window_manager.h"

int main(int argc, char const** argv)
{
    miral::MirRunner runner { argc, argv };

    miral::ExternalClientLauncher external_client_launcher {};
    std::optional<std::string> terminal_cmd {};

    auto run_startup_apps =
        [&external_client_launcher](const std::vector<std::string>& apps)
    {
        for (const auto& app : apps)
        {
            external_client_launcher.launch(app);
        }
    };

    const auto builtin_keybinds = [&](const MirEvent* event)
    {
        // Filter out non-input events
        if (miral::toolkit::mir_event_get_type(event) != mir_event_type_input)
        {
            return false;
        }
        const MirInputEvent* input_event = miral::toolkit::mir_event_get_input_event(event);

        // Filter out non-keyboard events and non key-down events
        if (miral::toolkit::mir_input_event_get_type(input_event) != mir_input_event_type_key)
        {
            return false;
        }
        const MirKeyboardEvent* key_event = miral::toolkit::mir_input_event_get_keyboard_event(input_event);
        if (miral::toolkit::mir_keyboard_event_action(key_event) != mir_keyboard_action_down)
        {
            return false;
        }

        // Check if Ctrl+Alt is pressed
        MirInputEventModifiers modifiers = miral::toolkit::mir_keyboard_event_modifiers(key_event);
        if (!(modifiers & mir_input_event_modifier_ctrl) || !(modifiers & mir_input_event_modifier_alt))
        {
            return false;
        }

        // Handle different key presses
        switch (miral::toolkit::mir_keyboard_event_keysym(key_event))
        {
        case XKB_KEY_Return: // Ctrl+Alt+Enter launches terminal
            if (terminal_cmd)
            {
                external_client_launcher.launch(*terminal_cmd);
                return true;
            }
            break;

        case XKB_KEY_BackSpace: // Ctrl+Alt+Backspace stops the server
            runner.stop();
            return true;
        }

        return false;
    };

    return runner.run_with({
        miral::set_window_management_policy<miral::MinimalWindowManager>(),
        external_client_launcher,
        miral::ConfigurationOption {
                                    run_startup_apps,
                                    "startup-app",
                                    "App to launch on startup (can be specified multiple times)",
                                    },
        miral::ConfigurationOption {
                                    [&terminal_cmd](const std::string& cmd)
    { terminal_cmd = cmd; },
                                    "terminal", "Terminal emulator command", "kitty" },
        miral::AppendEventFilter { builtin_keybinds },
        miral::Decorations::prefer_ssd(),
        miral::set_window_management_policy<mir3d::WindowManager>(),
        miral::CustomRenderer { [](std::unique_ptr<mir::graphics::gl::OutputSurface> output_surface,
                                    std::shared_ptr<mir::graphics::GLRenderingProvider> rendering_provider)
                                    -> std::unique_ptr<mir::renderer::Renderer>
    {
        return std::make_unique<mir3d::Renderer3D>(
            std::move(rendering_provider), std::move(output_surface));
    } },
    });
}
