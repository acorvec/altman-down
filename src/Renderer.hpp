#pragma once

#include <format>
#include <array>
#include <vector>
#include <unordered_map>
#include <glm/glm.hpp>

#include "Utils.hpp"
#include "Window.hpp"
#include "Surface.hpp"

namespace Magdalene {
    enum class OpacityMode {
        Invalid = 0,
        Transparent,
        Opaque
    };

    struct alignas(64) Vertex {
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

    struct OriginalInstanceData {
        float ox, oy, oz;
        float w, h;
        float ux, uy, uw, uh;
        float r, g, b, a;
    };

    using AdditionalInstanceData = std::array<
        float,
        (128 - sizeof(OriginalInstanceData)) / sizeof(float)
    >;

    struct alignas(64) InstanceData {
        OriginalInstanceData og;
        AdditionalInstanceData additionalData;
    };

    static_assert(sizeof(InstanceData) % 64 == 0);

    struct ShaderProgram {
        GLuint vertex, fragment;
        GLuint program;

        void CleanUp(const std::function<void(const Functions::Void&)>& run_gl_action);
    };

    struct ShaderManager {
        ShaderManager(
            const std::function<void(const Functions::Void&)>& run_gl_action,
            ILogger* logger
        );

        GLuint AddShaderProgram(
            size_t id,
            const string& vertex_code,
            const string& fragment_code
        );
        GLuint GetShaderProgram(size_t id);
        void CleanUp();

        void SetVector2fUniform(size_t id, string uniform_name, Math::Vector2f value);
        void SetSize2iUniform(size_t id, string uniform_name, Math::Size2i value);
        void SetFloatUniform(size_t id, string uniform_name, float value);
        void SetMat4Uniform(
            size_t id,
            string uniform_name,
            const glm::mat4& value
        );

    private:
        std::unordered_map<size_t, ShaderProgram> _programs;
        ILogger* _logger;
        std::function<void(const Functions::Void&)> _run_gl_action;
    };

    struct RenderContext {
        RenderContext(
            OpacityMode opacity_mode,
            const std::vector<ReferentialSurface*>& surfaces,
            GLuint shader_program
        );

        OpacityMode opacity_mode = OpacityMode::Invalid;
        std::vector<Surface*> main_surfaces = {};
        GLuint shader_program = 0;

        bool operator==(const RenderContext& other) const;
    };

    struct BaseHandles;

    struct InstanceVBO {
        InstanceVBO(
            ILogger* logger,
            const std::function<void(const Functions::Void&)>& run_gl_action,
            const std::function<void(const std::vector<Surface*>&)>& bind_textures
        );
        ~InstanceVBO();

        GLuint GetHandle() const;
        bool NeedsPointing() const;

        void CleanUp();
        void Point(
            const RenderContext& render_context,
            BaseHandles* base_handles
        );
        void ClearQueue();
        void QueueInstance(const InstanceData& instance);
        size_t UploadInstances(BaseHandles* base_handles);
        void SendDrawCommands(
            OpacityMode opacity_mode,
            BaseHandles* base_handles,
            GLuint shader_program,
            const std::vector<Surface*>& main_surfaces
        );

    private:
        static constexpr size_t START_INSTANCE_COUNT = 0x100;
        static constexpr size_t ALLOCATION_ALIGNMENT = 64;
        static constexpr float STEP = 2;

        void Reallocate();

        size_t CalculateResizeMultiplier() const;
        size_t CalculateRequiredByteCount() const;
        size_t CalculateAllocationByteCount() const;
        size_t CalculateAllocationCapacity() const;

        ILogger* _logger = nullptr;
        std::function<void(const Functions::Void&)> _run_gl_action = {};
        std::function<void(const std::vector<Surface*>&)> _bind_textures = {};
        unique_ptr<InstanceData[]> _instances = nullptr;
        size_t _resize_count = 0;
        size_t _instance_count = 0;
        GLuint _handle = OpenGLUtils::GetUnsetHandleValue();
        bool _needs_pointing = true;
        bool _has_run_cleanup = false;
    };

    struct BaseHandles {
        BaseHandles(
            ILogger* logger,
            const std::function<void(const Functions::Void&)>& run_gl_action,
            const std::vector<float>& vertices,
            const std::vector<GLuint>& indices
        );
        ~BaseHandles();

        GLuint GetVAO() const;
        GLuint GetVBO() const;
        GLuint GetEBO() const;
        bool NeedsPointing() const;

        void BindInstanceVBO(InstanceVBO* instance_vbo);
        void Point(
            const RenderContext& render_context,
            BaseHandles* base_handles
        );
        void CleanUp();

    private:
        ILogger* _logger = nullptr;
        std::function<void(const Functions::Void&)> _run_gl_action = {};
        GLuint _vao = OpenGLUtils::GetUnsetHandleValue();
        GLuint _vbo = OpenGLUtils::GetUnsetHandleValue();
        GLuint _ebo = OpenGLUtils::GetUnsetHandleValue();
        bool _needs_pointing = true;
        bool _has_run_cleanup = false;
    };

    struct InstanceHandles {
        unique_ptr<BaseHandles> base_handles;
        unique_ptr<InstanceVBO> instance_vbo;
    };
}

namespace std {
    template <>
    struct hash<Magdalene::RenderContext> {
        size_t operator()(const Magdalene::RenderContext& render_context) const noexcept {
            auto result = std::hash<Magdalene::OpacityMode>{}(render_context.opacity_mode);
            {
            auto other_hash = std::hash<GLuint>{}(render_context.shader_program);
            result = CombineHash(result, other_hash);
            }
            for (auto surface: render_context.main_surfaces) {
                auto other_hash = std::hash<Magdalene::Surface*>{}(surface);
                result = CombineHash(result, other_hash);
            }

            return result;
        }

    private:
        size_t CombineHash(size_t seed, size_t value) const noexcept {
            return seed ^ value + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
    };
}

namespace Magdalene {
    struct RenderContextManager {
        static constexpr bool ENABLED = true;

        RenderContextManager(
            ILogger* logger,
            const std::function<void(const Functions::Void&)>& run_gl_action,
            const std::function<void(const std::vector<Surface*>&)>& bind_textures
        );
        ~RenderContextManager();

        const std::unordered_map<RenderContext, InstanceHandles>* GetMap() const;
        InstanceHandles* Fetch(const RenderContext& render_context);
        void CleanUp();

    private:
        ILogger* _logger = nullptr;
        std::function<void(const Functions::Void&)> _run_gl_action;
        std::function<void(const std::vector<Surface*>&)> _bind_textures;
        // we keep an unordered_map here because of memory lifetime.
        // std::flat_map would not work, as the Renderer object may instantiate
        // another InstanceHandles object upon finding a brand new RenderContext.
        // this would potentially invalidate pointers and iterators if we were
        // using std::flat_map, and it could be a silent failure for some time.
        std::unordered_map<RenderContext, InstanceHandles> _map = {};
        bool _has_run_cleanup = false;
    };

    struct Renderer {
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
            OpacityMode opacity_mode,
            size_t shader_program_id,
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
        InstanceData CalculateInstanceData(
            Math::Rect2f destination,
            Math::Rect2f uv_coordinates,
            float z_axis,
            float alpha,
            float secondary_alpha,
            float rotation
        );
        void BindTextures(const std::vector<Surface*>& surfaces);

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
        void SendSurfaceDrawCommands(
            const std::vector<ReferentialSurface*>& surfaces,
            OpacityMode opacity_mode,
            GLuint shader_program
        );

        void SendInstancedDrawCommands(OpacityMode opacity_mode);
        void SendInstancedDrawCommands(
            OpacityMode opacity_mode,
            InstanceVBO* instance_vbo,
            BaseHandles* base_handles
        );

        ILogger* _logger = nullptr;
        Window* _window = nullptr;
        unique_ptr<RenderContextManager> _render_context_manager = nullptr;
        unique_ptr<ShaderManager> _shader_manager = nullptr;
        OpacityMode _opacity_mode;
        bool _has_called_on_program_exit = false;
        bool _has_called_begin_rendering = false;
        bool _has_called_end_rendering = true;
    };
}