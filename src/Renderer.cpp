#include "Renderer.hpp"

#include <glm/gtc/type_ptr.hpp>

namespace Magdalene {
    Vertex Vertex::GetWithPosition(Math::Vector2f position) const {
        auto result = *this;
        result.x = position.x;
        result.y = position.y;
        return result;
    }


    ShaderManager::ShaderManager(
        const std::function<void(const Functions::Void&)>& runGLAction,
        ILogger* logger
    ) :
        _runGLAction(runGLAction),
        _logger(logger) {

    }

    GLuint ShaderManager::GetShaderProgram(size_t id) {
        if (_programs.contains(id)) {
            return _programs.at(id).program;
        }
        return OpenGLUtils::GetUnsetHandleValue();
    }

    void ShaderManager::SetVector2fUniform(
        size_t id,
        string uniform_name,
        Math::Vector2f value
    ) {
        auto program = GetShaderProgram(id);
        if (OpenGLUtils::HandleIsUnset(program)) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}. "
                "this shader ID has not been created yet.",
                uniform_name,
                id
            );
            _logger->LogWarning(message);
            return;
        }

        _runGLAction([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _runGLAction([&]() {
            location = glGetUniformLocation(program, uniform_name.c_str());
        });
        if (location < 0) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}: "
                "this shader ID does not have a uniform named \"{}\".",
                uniform_name,
                id,
                uniform_name
            );
            _logger->LogWarning(message);
            return;
        }
        _runGLAction([&]() {
            glUniform2f(location, value.x, value.y);
        });
    }

    void ShaderManager::SetSize2iUniform(
        size_t id,
        string uniform_name,
        Math::Size2i value
    ) {
        auto program = GetShaderProgram(id);
        if (OpenGLUtils::HandleIsUnset(program)) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}. "
                "this shader ID has not been created yet.",
                uniform_name,
                id
            );
            _logger->LogWarning(message);
            return;
        }

        _runGLAction([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _runGLAction([&]() {
            location = glGetUniformLocation(program, uniform_name.c_str());
        });
        if (location < 0) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}: "
                "this shader ID does not have a uniform named \"{}\".",
                uniform_name,
                id,
                uniform_name
            );
            _logger->LogWarning(message);
            return;
        }
        _runGLAction([&]() {
            glUniform2f(location, value.w, value.h);
        });
    }

    void ShaderManager::SetFloatUniform(
        size_t id,
        string uniform_name,
        float value
    ) {
        auto program = GetShaderProgram(id);
        if (OpenGLUtils::HandleIsUnset(program)) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}. "
                "this shader ID has not been created yet.",
                uniform_name,
                id
            );
            _logger->LogWarning(message);
            return;
        }

        _runGLAction([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _runGLAction([&]() {
            location = glGetUniformLocation(program, uniform_name.c_str());
        });
        if (location < 0) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}: "
                "this shader ID does not have a uniform named \"{}\".",
                uniform_name,
                id,
                uniform_name
            );
            _logger->LogWarning(message);
            return;
        }
        _runGLAction([&]() {
            glUniform1f(location, value);
        });
    }

    void ShaderManager::SetMat4Uniform(
        size_t id,
        string uniform_name,
        const glm::mat4& value
    ) {
        auto program = GetShaderProgram(id);
        if (OpenGLUtils::HandleIsUnset(program)) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}. "
                "this shader ID has not been created yet.",
                uniform_name,
                id
            );
            _logger->LogWarning(message);
            return;
        }

        _runGLAction([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _runGLAction([&]() {
            location = glGetUniformLocation(program, uniform_name.c_str());
        });
        if (location < 0) {
            string message = std::format(
                "unable to set \"{}\" uniform of shader ID {}: "
                "this shader ID does not have a uniform named \"{}\".",
                uniform_name,
                id,
                uniform_name
            );
            _logger->LogWarning(message);
            return;
        }
        _runGLAction([&]() {
            glUniformMatrix4fv(
                location,
                1, GL_FALSE,
                glm::value_ptr(value)
            );
        });
    }

    GLuint ShaderManager::AddShaderProgram(
        size_t id,
        const string& vertex_code,
        const string& fragment_code
    ) {
        auto vertex_shader = [&]() {
            GLuint result = 0;
            _runGLAction([&]() {
                result = glCreateShader(GL_VERTEX_SHADER);
            });
            const char* code = vertex_code.c_str();
            _runGLAction([&]() {
                glShaderSource(
                    result,
                    1,
                    &code,
                    nullptr
                );
            });
            _runGLAction([&]() {
                glCompileShader(result);
            });

            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _runGLAction([&]() {
                glGetShaderiv(result, GL_COMPILE_STATUS, &status);
            });

            if (!status) {
                _runGLAction([&]() {
                    glGetShaderInfoLog(
                        result,
                        BUFFER_LENGTH - 1,
                        nullptr,
                        buffer_begin
                    );
                });

                const string error_message(buffer_begin);
                const auto to_log = "vertex shader compilation failed.\n" + error_message;
                _logger->LogError(to_log);
                return OpenGLUtils::GetUnsetHandleValue();
            }

            _logger->LogInfo("successfully compiled vertex shader.");
            return result;
        }();

        if (OpenGLUtils::HandleIsUnset(vertex_shader)) {
            return OpenGLUtils::GetUnsetHandleValue();
        }

        auto fragment_shader = [&]() {
            GLuint result = 0;
            _runGLAction([&]() {
                result = glCreateShader(GL_FRAGMENT_SHADER);
            });
            const char* code = fragment_code.c_str();
            _runGLAction([&]() {
                glShaderSource(
                    result,
                    1,
                    &code,
                    nullptr
                );
            });
            _runGLAction([&]() {
                glCompileShader(result);
            });

            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _runGLAction([&]() {
                glGetShaderiv(result, GL_COMPILE_STATUS, &status);
            });

            if (!status) {
                _runGLAction([&]() {
                    glGetShaderInfoLog(
                        result,
                        BUFFER_LENGTH - 1,
                        nullptr,
                        buffer_begin
                    );
                });

                const string error_message(buffer_begin);
                const auto to_log = "fragment shader compilation failed.\n" + error_message;
                _logger->LogError(to_log);
                return OpenGLUtils::GetUnsetHandleValue();
            }

            _logger->LogInfo("successfully compiled fragment ertex shader.");
            return result;
        }();

        if (OpenGLUtils::HandleIsUnset(fragment_shader)) {
            return OpenGLUtils::GetUnsetHandleValue();
        }

        auto program = [&]() {
            GLuint program = 0;
            _runGLAction([&]() {
                program = glCreateProgram();
            });

            _runGLAction([&]() {
                glAttachShader(program, vertex_shader);
            });
            _runGLAction([&]() {
                glAttachShader(program, fragment_shader);
            });

            _runGLAction([&]() {
                glLinkProgram(program);
            });

            // check the status of the linking
            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _runGLAction([&]() {
                glGetProgramiv(program, GL_LINK_STATUS, &status);
            });

            if (!status) {
                _runGLAction([&]() {
                    glGetProgramInfoLog(
                        program,
                        BUFFER_LENGTH - 1,
                        nullptr,
                        buffer_begin
                    );
                });

                const string error_message(buffer_begin);
                const string& em = error_message;
                _logger->LogError("Shader program linking failed.\n" + em);
                return OpenGLUtils::GetUnsetHandleValue();
            }

            _runGLAction([&]() {
                glUseProgram(program);
            });
            return program;
        }();

        ShaderProgram result { vertex_shader, fragment_shader, program };
        _programs.insert({ id, result });
        return program;
    }


    Renderer::Renderer(Window* window, ILogger* logger) :
        _window(window),
        _logger(logger),
        _shader_manager([&](const Functions::Void& action) {
            RunGLAction(action);
        }, _logger) {
        gladLoadGL(static_cast<GLADloadfunc>(glfwGetProcAddress));
        RunGLAction([]() {
            glEnable(GL_DEBUG_OUTPUT);
        });
        RunGLAction([this]() {
            glDebugMessageCallback(
                HandleGLDebugMessage,
                static_cast<const void*>(_logger)
            );
        });
    }

    Renderer::~Renderer() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that OnProgramExit was called.
        if (!_has_called_on_program_exit) {
            wstring message = {
                L"unable to confirm that Renderer::OnProgramExit was called. "
                L"program exit may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif
    }

    void Renderer::HandleGLDebugMessage(
        GLenum source,
        GLenum type,
        GLuint id,
        GLenum severity,
        GLsizei length,
        const GLchar* message,
        const void* user_param
    ) {
        // yuck
        auto const_logger = static_cast<const ILogger*>(user_param);
        auto logger = const_cast<ILogger*>(const_logger);

        switch (severity) {
        case GL_DEBUG_SEVERITY_HIGH:
            logger->LogError(message);
            break;
        case GL_DEBUG_SEVERITY_MEDIUM:
            logger->LogWarning(message);
            break;
        case GL_DEBUG_SEVERITY_LOW:
        case GL_DEBUG_SEVERITY_NOTIFICATION:
            logger->LogInfo(message);
            break;
        }
    }

    void Renderer::OnProgramExit() {
        OnProgramReset();
        #if COMPILE_CONFIG_DEBUG
        _has_called_on_program_exit = true;
        #endif
    }

    void Renderer::OnProgramReset() {

    }

    void Renderer::BeginRendering() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that EndRendering was called.
        if (!_has_called_end_rendering) {
            wstring message = {
                L"unable to confirm that Renderer::EndRendering was called. "
                L"update may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif

        auto window_size = _window->GetSize();
        RunGLAction([&]() {
            glViewport(0, 0, window_size.w, window_size.h);
        });

        #if COMPILE_CONFIG_DEBUG
        _has_called_begin_rendering = true;
        _has_called_end_rendering = false;
        #endif
    }

    void Renderer::DrawSurface(
        const std::vector<ReferentialSurface*>& surfaces,
        Math::Rect2f destination,
        Math::Rect2f camera_rect,
        float camera_rotation,
        float z_axis,
        float alpha,
        float secondary_alpha,
        float rotation
    ) {
        auto collision = Math::CollideRectangles(
            destination, camera_rect,
            -rotation, -camera_rotation
        );
        if (!collision) {
            return;
        }
        auto first_surface = surfaces.at(0);
        auto uv_coords = first_surface->CalculateUVCoordinates();

        auto draw_without_texture_atlas = [&]() {
            auto vertices = CalculateVertices(
                destination,
                uv_coords,
                z_axis,
                alpha,
                secondary_alpha,
                rotation
            );

            SurfaceHandles new_handles;
            auto main_surface = first_surface->GetMainSurface();
            auto old_handles = main_surface->GetHandles();
            if (old_handles) {
                new_handles = *old_handles;
            }
            else {
                CreateSurfaceVAO(new_handles);
                CreateSurfaceVBO(new_handles, vertices);
                CreateSurfaceEBO(new_handles);

                PointSurfaceVAOs(new_handles);
                main_surface->SetHandles(new_handles);
            }
            UpdateSurfaceVertices(new_handles, vertices);
            SendSurfaceDrawCommands(surfaces);
        };

        draw_without_texture_atlas();
    }

    void Renderer::EndRendering() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that BeginRendering was called.
        if (!_has_called_begin_rendering) {
            wstring message = {
                L"unable to confirm that Renderer::BeginRendering was called. "
                L"update may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif

        #if COMPILE_CONFIG_DEBUG
        _has_called_end_rendering = true;
        _has_called_begin_rendering = false;
        #endif
    }

    void Renderer::Clear(Math::Colour4i colour) {
        auto divisor = static_cast<float>(0xff);
        RunGLAction([&]() {
            glClearColor(
                colour.r / divisor,
                colour.g / divisor,
                colour.b / divisor,
                colour.a / divisor
            );
        });

        GLboolean previous_depth_mask = false;
        RunGLAction([&]() {
            glGetBooleanv(GL_DEPTH_WRITEMASK, &previous_depth_mask);
        });
        RunGLAction([]() {
            glDepthMask(GL_TRUE);
        });
        RunGLAction([&]() {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        });
        RunGLAction([&]() {
            glDepthMask(previous_depth_mask);
        });
    }

    GLuint Renderer::CreateTexture(Math::Size2i size, const Math::Colour4i* pixels) {
        GLuint result = 0;
        RunGLAction([&]() {
            glGenTextures(1, &result);
        });
        RunGLAction([]() {
            glActiveTexture(GL_TEXTURE0);
        });
        RunGLAction([&]() {
            glBindTexture(GL_TEXTURE_2D, result);
        });

        RunGLAction([]() {
            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MIN_FILTER,
                GL_NEAREST
            );
        });
        RunGLAction([]() {
            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MAG_FILTER,
                GL_NEAREST
            );
        });
        RunGLAction([]() {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        });
        RunGLAction([]() {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        });

        RunGLAction([&]() {
            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RGBA8,
                size.w,
                size.h,
                0,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                static_cast<const void*>(pixels)
            );
        });
        return result;
    }

    void Renderer::DeleteVAO(GLuint handle) {
        RunGLAction([]() {
            glBindVertexArray(0);
        });
        RunGLAction([&]() {
            glDeleteVertexArrays(1, &handle);
        });
    }

    void Renderer::DeleteVBO(const GLuint handle) {
        RunGLAction([&]() {
            glDeleteBuffers(1, &handle);
        });
    }

    void Renderer::DeleteEBO(const GLuint handle) {
        RunGLAction([&]() {
            glDeleteBuffers(1, &handle);
        });
    }

    void Renderer::DeleteTexture(const GLuint handle) {
        RunGLAction([&]() {
            glDeleteTextures(1, &handle);
        });
    }

    ShaderManager* Renderer::GetShaderManager() {
        return &_shader_manager;
    }

    void Renderer::RunGLAction(const Functions::Void& action) {
        action();
        const GLenum err = glGetError();
        if (err != GL_NO_ERROR) {
            string message = std::format(
                "GLAD error occurred: code {}",
                static_cast<int>(err)
            );
            _logger->LogError(message);
        }
    }

    std::vector<Vertex> Renderer::CalculateVertices(
        Math::Rect2f destination,
        Math::Rect2f uv_coordinates,
        float z_axis,
        float alpha,
        float secondary_alpha,
        float rotation
    ) {
        const auto& dest = destination;
        const auto& uv = uv_coordinates;
        constexpr float HALF = 1 / 2.0f;

        const float r = 1, g = 1, b = 1, a = alpha;

        std::vector<Vertex> result = {};
        result.reserve(4);

        std::array<float, 2> additional_data = {};

        const Vertex negneg = {
            -HALF, -HALF,
            dest.left_x + (dest.w / 2.0f),
            dest.top_y + (dest.h / 2.0f),
            z_axis,
            dest.w, dest.h,
            uv.left_x, uv.top_y, uv.w, uv.h,
            r, g, b, a,
            rotation,
            additional_data
        };
        result.push_back(negneg);
        result.push_back(negneg.GetWithPosition({ HALF, -HALF }));
        result.push_back(negneg.GetWithPosition({ HALF, HALF }));
        result.push_back(negneg.GetWithPosition({ -HALF, HALF }));

        return result;
    }

    void Renderer::CreateSurfaceVAO(SurfaceHandles& handles) {
        GLuint& handle = handles.vao;
        RunGLAction([&]() {
            glGenVertexArrays(1, &handle);
        });
        RunGLAction([&]() {
            glBindVertexArray(handle);
        });
    }

    void Renderer::CreateSurfaceVBO(
        SurfaceHandles& handles,
        const std::vector<Vertex>& vertices
    ) {
        GLuint& handle = handles.vbo;
        RunGLAction([&]() {
            glGenBuffers(1, &handle);
        });
        RunGLAction([&]() {
            glBindBuffer(GL_ARRAY_BUFFER, handle);
        });
        RunGLAction([&]() {
            glBufferData(
                GL_ARRAY_BUFFER,
                vertices.size() * sizeof(Vertex),
                static_cast<const void*>(vertices.data()),
                GL_DYNAMIC_DRAW
            );
        });
    }

    void Renderer::CreateSurfaceEBO(SurfaceHandles& handles) {
        GLuint& handle = handles.ebo;
        RunGLAction([&]() {
            glBindVertexArray(handles.vao);
        });
        RunGLAction([&]() {
            glGenBuffers(1, &handle);
        });
        RunGLAction([&]() {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
        });
        RunGLAction([&]() {
            glBufferData(
                GL_ELEMENT_ARRAY_BUFFER,
                INDICES.size() * sizeof(INDICES[0]),
                (void*)INDICES.data(),
                GL_DYNAMIC_DRAW
            );
        });
    }

    void Renderer::UpdateSurfaceVertices(
        const SurfaceHandles& handles,
        const std::vector<Vertex>& vertices
    ) {
        RunGLAction([&]() {
            glBindBuffer(GL_ARRAY_BUFFER, handles.vbo);
        });
        RunGLAction([&]() {
            glBufferData(
                GL_ARRAY_BUFFER,
                vertices.size() * sizeof(vertices[0]),
                nullptr,
                GL_DYNAMIC_DRAW
            );
        });
        RunGLAction([&]() {
            glBufferSubData(
                GL_ARRAY_BUFFER, 0,
                vertices.size() * sizeof(vertices[0]),
                (Vertex*)vertices.data()
            );
        });
    }

    void Renderer::PointSurfaceVAOs(const SurfaceHandles& handles) {
        RunGLAction([&]() {
            glBindVertexArray(handles.vao);
        });

        GLuint nextIndex = 0;
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, x)
            );
        });
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                3,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, ox)
            );
        });
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, w)
            );
        });
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, ux)
            );
        });
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, r)
            );
        });
        RunGLAction([&]() {
            glVertexAttribPointer(
                nextIndex++,
                1,
                GL_FLOAT,
                GL_FALSE,
                sizeof(Vertex),
                (void*)offsetof(Vertex, rotation)
            );
        });

        for (GLuint index = 0; index < nextIndex; index++) {
            RunGLAction([&]() {
                glEnableVertexAttribArray(index);
            });
        }

        RunGLAction([]() {
            glBindVertexArray(0);
        });
        RunGLAction([]() {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        });
    }

    void Renderer::SendSurfaceDrawCommands(const std::vector<ReferentialSurface*>& surfaces) {
        if (surfaces.size() == 0) {
            string message = {
                "draw commands cannot be sent without at least one surface."
            };
            _logger->LogError(message);
            return;
        }

        auto first_surface = surfaces.at(0);
        auto main_surface = first_surface->GetMainSurface();

        auto handles = main_surface->GetHandles();
        if (!handles) {
            string message = {
                "unable to get a surface's handles "
                "during Renderer::SendSurfaceDrawCommands."
            };
            _logger->LogError(message);
            return;
        }

        RunGLAction([&]() {
            glBindVertexArray(handles->vao);
        });
        RunGLAction([&]() {
            glBindBuffer(GL_ARRAY_BUFFER, handles->vbo);
        });
        RunGLAction([&]() {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handles->ebo);
        });

        size_t shader_program_id = 0;
        GLuint shader_program = _shader_manager.GetShaderProgram(shader_program_id);
        if (OpenGLUtils::HandleIsUnset(shader_program)) {
            string message = std::format(
                "unable to get shader program with id {}.",
                shader_program_id
            );
            _logger->LogError(message);
            return;
        }
        RunGLAction([&]() {
            glUseProgram(shader_program);
        });

        for (size_t index = 0; index < surfaces.size(); index++) {
            auto surface = surfaces.at(index);
            auto main_surface = surface->GetMainSurface();
            GLuint texture = main_surface->GetTexture();

            RunGLAction([&]() {
                glActiveTexture(GL_TEXTURE0 + index);
            });
            RunGLAction([&]() {
                glBindTexture(GL_TEXTURE_2D, texture);
            });
        }

        RunGLAction([&]() {
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        });
        RunGLAction([]() {
            glBindVertexArray(0);
        });
        RunGLAction([]() {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        });
        RunGLAction([]() {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        });
    }
}