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

#ifndef MIR_3D_RENDERER_3D_H_
#define MIR_3D_RENDERER_3D_H_

#include <mir/geometry/rectangle.h>
#include <mir/graphics/platform.h>
#include <mir/graphics/renderable.h>
#include <mir/renderer/gl/context.h>
#include <mir/renderer/gl/gl_surface.h>
#include <mir/renderer/renderer.h>

#include <glm/mat4x4.hpp>

#include <miral/window.h>

#include <GLES2/gl2.h>

namespace mir3d
{
class Renderer3D final : public mir::renderer::Renderer
{
public:
    Renderer3D(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_interface,
        std::unique_ptr<mir::graphics::gl::OutputSurface> output);
    virtual ~Renderer3D();

    // These are called with a valid GL context:
    void set_viewport(mir::geometry::Rectangle const& rect) override;
    void set_output_transform(glm::mat2 const&) override;
    void set_output_filter(MirOutputFilter filter) override;
    auto render(mir::graphics::RenderableList const&) const
        -> std::unique_ptr<mir::graphics::Framebuffer> override;

    // This is called _without_ a GL context:
    void suspend() override;

    struct Program
    {
        GLuint id = 0;
        /* 8 is the minimum number of texture units a GL implementation can provide
         * and should comfortably provide enough textures for any conceivable buffer
         * format
         */
        std::array<GLint, 8> tex_uniforms;
        GLint position_attr = -1;
        GLint texcoord_attr = -1;
        GLint centre_uniform = -1;
        GLint oriented_centre = -1;
        GLint display_transform_uniform = -1;
        GLint orientation_transform_uniform = -1;
        GLint transform_uniform = -1;
        GLint screen_to_gl_coords_uniform = -1;
        GLint alpha_uniform = -1;
        mutable long long last_used_frameno = 0;

        Program(GLuint program_id);
    };

private:
    class OutputFilter;
    std::unique_ptr<OutputFilter> const output_surface;

    GLfloat clear_color[4];

    mutable long long frameno = 0;

    void draw(mir::graphics::Renderable const& renderable) const;
    void update_gl_viewport();

    class ProgramFactory;
    std::unique_ptr<ProgramFactory> const program_factory;
    mir::geometry::Rectangle viewport;
    glm::mat4 screen_to_gl_coords;
    glm::mat4 display_transform;
    std::shared_ptr<mir::graphics::GLRenderingProvider> const gl_interface;
};
}

#endif
