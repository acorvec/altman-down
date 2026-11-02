#pragma once

#include <format>
#include <array>
#include <vector>
#include <map>
#include <glm/glm.hpp>

#include "Utils.hpp"
#include "Window.hpp"
#include "Surface.hpp"

namespace Magdalene {
    struct Vertex {
        float x, y;
        float ox, oy, oz;
        float w, h;
        float ux, uy, uw, uh;
        float r, g, b, a;
        float rotation;
        std::array<float, 2> additional_data;
        std::array<float, (128 - 72) / sizeof(float)> padding;

        Vertex GetWithPosition(Math::Vector2f position) const;
    };

    struct ShaderProgram {
        GLuint vertex, fragment;
        GLuint program;
    };

    struct ShaderManager {
        ShaderManager(
            const std::function<void(const Functions::Void&)>& runGLAction,
            ILogger* logger
        );

        GLuint AddShaderProgram(
            size_t id,
            const string& vertex_code,
            const string& fragment_code
        );
        GLuint GetShaderProgram(size_t id);

        void SetVector2fUniform(size_t id, string uniform_name, Math::Vector2f value);
        void SetSize2iUniform(size_t id, string uniform_name, Math::Size2i value);
        void SetFloatUniform(size_t id, string uniform_name, float value);
        void SetMat4Uniform(
            size_t id,
            string uniform_name,
            const glm::mat4& value
        );

    private:
        std::map<size_t, ShaderProgram> _programs;
        ILogger* _logger;
        std::function<void(const Functions::Void&)> _runGLAction;
    };

    struct Renderer {
        static constexpr int ERROR_MESSAGE_BUFFER_LENGTH = 0x100;

        Renderer(Window* window, ILogger* logger);
        ~Renderer();

        static void HandleGLDebugMessage(
            GLenum source,
            GLenum type,
            GLuint id,
            GLenum severity,
            GLsizei length,
            const GLchar* message,
            const void* user_param
        );

        void OnProgramExit();
        void OnProgramReset();

        void BeginRendering();
        void StartDrawingOpaques();
        void StartDrawingTransparents();
        void DrawSurface(
            const std::vector<ReferentialSurface*>& surfaces,
            Math::Rect2f destination,
            Math::Rect2f camera_rect,
            float camera_rotation,
            float z_axis,
            float alpha,
            float secondary_alpha,
            float rotation
        );
        void EndRendering();

        void Clear(Math::Colour4i colour);

        GLuint CreateTexture(Math::Size2i size, const Math::Colour4i* pixels);

        void DeleteVAO(GLuint handle);
        void DeleteVBO(GLuint handle);
        void DeleteEBO(GLuint handle);
        void DeleteTexture(GLuint handle);

        ShaderManager* GetShaderManager();

    private:
        static constexpr std::array<GLuint, 6> INDICES = {
            0, 1, 3,
            1, 2, 3
        };
        static constexpr std::array<float, 8> VERTICES = {
            -0.5f, -0.5f,
             0.5f, -0.5f,
             0.5f,  0.5f,
            -0.5f,  0.5f
        };

        void RunGLAction(const Functions::Void& action);

        inline auto RunGLFunction(const auto& function) {
            const auto result = function();
            const GLenum err = glGetError();
            if (err != GL_NO_ERROR) {
                string message = std::format(
                    "GLAD error occurred: code {}",
                    static_cast<int>(err)
                );
                _logger->LogError(message);
            }
            return result;
        }

        std::vector<Vertex> CalculateVertices(
            Math::Rect2f destination,
            Math::Rect2f uv_coordinates,
            float z_axis,
            float alpha,
            float secondary_alpha,
            float rotation
        );

        void CreateSurfaceVAO(SurfaceHandles& handles);
        void CreateSurfaceVBO(
            SurfaceHandles& handles,
            const std::vector<Vertex>& vertices
        );
        void CreateSurfaceEBO(SurfaceHandles& handles);
        void UpdateSurfaceVertices(
            const SurfaceHandles& handles,
            const std::vector<Vertex>& vertices
        );
        void PointSurfaceVAOs(const SurfaceHandles& handles);
        void SendSurfaceDrawCommands(const std::vector<ReferentialSurface*>& surfaces);

        ILogger* _logger = nullptr;
        Window* _window = nullptr;
        ShaderManager _shader_manager;
        bool _has_called_on_program_exit = false;
        bool _has_called_begin_rendering = false;
        bool _has_called_end_rendering = true;
    };
}