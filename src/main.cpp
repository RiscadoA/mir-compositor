#include <miral/append_event_filter.h>
#include <miral/configuration_option.h>
#include <miral/decorations.h>
#include <miral/external_client.h>
#include <miral/minimal_window_manager.h>
#include <miral/runner.h>
#include <miral/set_window_management_policy.h>
#include <miral/toolkit_event.h>

using namespace miral;
using namespace miral::toolkit;

int main(int argc, char const **argv) {
  MirRunner runner{argc, argv};

  ExternalClientLauncher external_client_launcher{};
  std::optional<std::string> terminal_cmd{};

  auto run_startup_apps =
      [&external_client_launcher](const std::vector<std::string> &apps) {
        for (const auto &app : apps) {
          external_client_launcher.launch(app);
        }
      };

  const auto builtin_keybinds = [&](const MirEvent *event) {
    // Filter out non-input events
    if (mir_event_get_type(event) != mir_event_type_input) {
      return false;
    }
    const MirInputEvent *input_event = mir_event_get_input_event(event);

    // Filter out non-keyboard events and non key-down events
    if (mir_input_event_get_type(input_event) != mir_input_event_type_key) {
      return false;
    }
    const MirKeyboardEvent *key_event =
        mir_input_event_get_keyboard_event(input_event);
    if (mir_keyboard_event_action(key_event) != mir_keyboard_action_down) {
      return false;
    }

    // Check if Ctrl+Alt is pressed
    MirInputEventModifiers modifiers = mir_keyboard_event_modifiers(key_event);
    if (!(modifiers & mir_input_event_modifier_ctrl) ||
        !(modifiers & mir_input_event_modifier_alt)) {
      return false;
    }

    // Handle different key presses
    switch (mir_keyboard_event_keysym(key_event)) {
    case XKB_KEY_Return: // Ctrl+Alt+Enter launches terminal
      if (terminal_cmd) {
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
      set_window_management_policy<MinimalWindowManager>(),
      external_client_launcher,
      miral::ConfigurationOption{
          run_startup_apps,
          "startup-app",
          "App to launch on startup (can be specified multiple times)",
      },
      miral::ConfigurationOption{
          [&terminal_cmd](const std::string &cmd) { terminal_cmd = cmd; },
          "terminal", "Terminal emulator command", "kitty"},
      miral::AppendEventFilter{builtin_keybinds},
      miral::Decorations::prefer_ssd(),
  });
}
