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

#include "window_manager.h"

mir3d::WindowManager::WindowManager(miral::WindowManagerTools const& tools) :
    tools { tools }
{
}

void mir3d::WindowManager::advise_begin() { }
void mir3d::WindowManager::advise_end() { }

void mir3d::WindowManager::advise_new_window(miral::WindowInfo const& window_info)
{
}

void mir3d::WindowManager::advise_delete_window(miral::WindowInfo const& window_info)
{
}

auto mir3d::WindowManager::place_new_window(
    miral::ApplicationInfo const& app_info,
    miral::WindowSpecification const& requested_specification)
    -> miral::WindowSpecification
{
    // TODO: customize final_specification
    return requested_specification;
}

void mir3d::WindowManager::handle_window_ready(miral::WindowInfo& window_info)
{
    // tools.select_active_window(window_info.window());
}

void mir3d::WindowManager::handle_modify_window(miral::WindowInfo& window_info, miral::WindowSpecification const& modifications) { }

void mir3d::WindowManager::handle_raise_window(miral::WindowInfo& window_info)
{
}

auto mir3d::WindowManager::confirm_placement_on_display(miral::WindowInfo const& window_info, MirWindowState new_state, miral::Rectangle const& new_placement) -> miral::Rectangle
{
    return miral::Rectangle { new_placement };
}

bool mir3d::WindowManager::handle_keyboard_event(MirKeyboardEvent const* event)
{
    return false;
}

bool mir3d::WindowManager::handle_touch_event(MirTouchEvent const* event)
{
    return false;
}

bool mir3d::WindowManager::handle_pointer_event(MirPointerEvent const* event)
{
    return false;
}

void mir3d::WindowManager::advise_focus_lost(miral::WindowInfo const& window_info)
{
}

void mir3d::WindowManager::advise_focus_gained(miral::WindowInfo const& window_info)
{
}

void mir3d::WindowManager::advise_state_change(miral::WindowInfo const& window_info, MirWindowState state)
{
}

void mir3d::WindowManager::advise_move_to(miral::WindowInfo const& window_info, miral::Point top_left)
{
}

void mir3d::WindowManager::advise_resize(miral::WindowInfo const& window_info, miral::Size const& new_size)
{
}

void mir3d::WindowManager::handle_request_move(miral::WindowInfo& window_info, MirInputEvent const* input_event)
{
    // Ignore move requests for now
}

void mir3d::WindowManager::handle_request_resize(miral::WindowInfo& window_info, MirInputEvent const* input_event, MirResizeEdge edge)
{
    // Ignore resize requests for now
}

void mir3d::WindowManager::advise_output_create(miral::Output const& output)
{
    // TODO: handle multiple outputs
}

void mir3d::WindowManager::advise_output_update(miral::Output const& updated, miral::Output const& original)
{
    // TODO: handle output updates
}

void mir3d::WindowManager::advise_output_delete(miral::Output const& output)
{
    // TODO: handle multiple outputs
}

auto mir3d::WindowManager::confirm_inherited_move(miral::WindowInfo const& window_info, miral::Displacement movement) -> miral::Rectangle
{
    return { window_info.window().top_left() + movement, window_info.window().size() };
}
