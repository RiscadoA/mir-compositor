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

#ifndef MIR_3D_CAMERA_H_
#define MIR_3D_CAMERA_H_

#include <mir/geometry/dimensions.h>

namespace mir3d
{
using namespace mir::geometry;

namespace generic
{
    struct ZTag
    {
    };

    template <typename T>
    using Z = Value<T, ZTag>;
}

using Z = generic::Z<int>;

class Camera
{
public:
    Camera() = default;
    virtual ~Camera() = default;
};
}

#endif