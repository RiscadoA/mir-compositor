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

#ifndef MIR_3D_WINDOW_MANAGER_H_
#define MIR_3D_WINDOW_MANAGER_H_

#include <miral/window_management_policy.h>
#include <miral/window_manager_tools.h>

namespace mir3d
{
class WindowManager : public miral::WindowManagementPolicy
{
public:
    WindowManager(miral::WindowManagerTools const& tools);
    ~WindowManager() override = default;

    void advise_begin() override;
    void advise_end() override;

    auto place_new_window(
        miral::ApplicationInfo const& app_info,
        miral::WindowSpecification const& requested_specification) -> miral::WindowSpecification
        override;

    void handle_window_ready(miral::WindowInfo& window_info) override;
    void handle_modify_window(miral::WindowInfo& window_info, miral::WindowSpecification const& modifications) override;
    void handle_raise_window(miral::WindowInfo& window_info) override;

    auto confirm_placement_on_display(
        miral::WindowInfo const& window_info,
        MirWindowState new_state,
        miral::Rectangle const& new_placement) -> miral::Rectangle
        override;

    bool handle_keyboard_event(MirKeyboardEvent const* event) override;
    bool handle_touch_event(MirTouchEvent const* event) override;
    bool handle_pointer_event(MirPointerEvent const* event) override;

    void advise_new_window(miral::WindowInfo const& window_info) override;
    void advise_focus_lost(miral::WindowInfo const& window_info) override;
    void advise_focus_gained(miral::WindowInfo const& window_info) override;
    void advise_state_change(miral::WindowInfo const& window_info, MirWindowState state) override;

    void advise_move_to(miral::WindowInfo const& window_info, miral::Point top_left) override;
    void advise_resize(miral::WindowInfo const& window_info, miral::Size const& new_size) override;
    void advise_delete_window(miral::WindowInfo const& window_info) override;

    void handle_request_move(miral::WindowInfo& window_info, MirInputEvent const* input_event) override;
    void handle_request_resize(miral::WindowInfo& window_info, MirInputEvent const* input_event, MirResizeEdge edge) override;

    void advise_output_create(miral::Output const& output) override;
    void advise_output_update(miral::Output const& updated, miral::Output const& original) override;
    void advise_output_delete(miral::Output const& output) override;

    auto confirm_inherited_move(miral::WindowInfo const& window_info, miral::Displacement movement) -> miral::Rectangle override;

private:
    miral::WindowManagerTools tools;
};
}

#endif