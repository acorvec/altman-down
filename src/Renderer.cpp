#include "Renderer.hpp"

#include <glm/gtc/type_ptr.hpp>

namespace Magdalene {
    Vertex Vertex::GetWithPosition(Math::Vector2f position) const {
        auto result = *this;
        result.x = position.x;
        result.y = position.y;
        return result;
    }


    void ShaderProgram::CleanUp(const std::function<void(const Functions::Void&)>& run_gl_action) {
        run_gl_action([&]() {
            glDetachShader(program, vertex);
        });
        run_gl_action([&]() {
            glDetachShader(program, fragment);
        });
        run_gl_action([&]() {
            glDeleteShader(vertex);
        });
        run_gl_action([&]() {
            glDeleteShader(fragment);
        });
        run_gl_action([&]() {
            glDeleteProgram(program);
        });

        program = OpenGLUtils::GetUnsetHandleValue();
        vertex = OpenGLUtils::GetUnsetHandleValue();
        fragment = OpenGLUtils::GetUnsetHandleValue();
    }


    ShaderManager::ShaderManager(
        const std::function<void(const Functions::Void&)>& run_gl_action,
        ILogger* logger
    ) :
        _run_gl_action(run_gl_action),
        _logger(logger) {

    }

    GLuint ShaderManager::GetShaderProgram(size_t id) {
        if (_programs.contains(id)) {
            return _programs.at(id).program;
        }
        return OpenGLUtils::GetUnsetHandleValue();
    }

    void ShaderManager::CleanUp() {
        _run_gl_action([]() {
            glUseProgram(0);
        });
        for (auto& pair : _programs) {
            ShaderProgram& program = pair.second;
            program.CleanUp(_run_gl_action);
        }
        _programs.clear();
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

        _run_gl_action([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _run_gl_action([&]() {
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
        _run_gl_action([&]() {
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

        _run_gl_action([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _run_gl_action([&]() {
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
        _run_gl_action([&]() {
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

        _run_gl_action([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _run_gl_action([&]() {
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
        _run_gl_action([&]() {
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

        _run_gl_action([&]() {
            glUseProgram(program);
        });
        GLint location = 0;
        _run_gl_action([&]() {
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
        _run_gl_action([&]() {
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
            _run_gl_action([&]() {
                result = glCreateShader(GL_VERTEX_SHADER);
            });
            const char* code = vertex_code.c_str();
            _run_gl_action([&]() {
                glShaderSource(
                    result,
                    1,
                    &code,
                    nullptr
                );
            });
            _run_gl_action([&]() {
                glCompileShader(result);
            });

            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _run_gl_action([&]() {
                glGetShaderiv(result, GL_COMPILE_STATUS, &status);
            });

            if (!status) {
                _run_gl_action([&]() {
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
            _run_gl_action([&]() {
                result = glCreateShader(GL_FRAGMENT_SHADER);
            });
            const char* code = fragment_code.c_str();
            _run_gl_action([&]() {
                glShaderSource(
                    result,
                    1,
                    &code,
                    nullptr
                );
            });
            _run_gl_action([&]() {
                glCompileShader(result);
            });

            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _run_gl_action([&]() {
                glGetShaderiv(result, GL_COMPILE_STATUS, &status);
            });

            if (!status) {
                _run_gl_action([&]() {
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

            _logger->LogInfo("successfully compiled fragment shader.");
            return result;
        }();

        if (OpenGLUtils::HandleIsUnset(fragment_shader)) {
            return OpenGLUtils::GetUnsetHandleValue();
        }

        auto program = [&]() {
            GLuint program = 0;
            _run_gl_action([&]() {
                program = glCreateProgram();
            });

            _run_gl_action([&]() {
                glAttachShader(program, vertex_shader);
            });
            _run_gl_action([&]() {
                glAttachShader(program, fragment_shader);
            });

            _run_gl_action([&]() {
                glLinkProgram(program);
            });

            // check the status of the linking
            constexpr int BUFFER_LENGTH = Renderer::ERROR_MESSAGE_BUFFER_LENGTH;

            int status = 0;
            std::array<char, BUFFER_LENGTH> buffer = {};
            char* buffer_begin = &buffer[0];

            _run_gl_action([&]() {
                glGetProgramiv(program, GL_LINK_STATUS, &status);
            });

            if (!status) {
                _run_gl_action([&]() {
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

            _run_gl_action([&]() {
                glUseProgram(program);
            });
            return program;
        }();

        ShaderProgram result { vertex_shader, fragment_shader, program };
        _programs.insert({ id, result });
        return program;
    }


    RenderContext::RenderContext(
        OpacityMode opacity_mode,
        const std::vector<ReferentialSurface*>& surfaces,
        GLuint shader_program
    ) :
        opacity_mode(opacity_mode),
        shader_program(shader_program)
    {
        main_surfaces = GraphicsUtils::RemoveDuplicateMainSurfaces(surfaces);
    }


    bool RenderContext::operator==(const RenderContext& other) const {
        if (other.opacity_mode != this->opacity_mode) {
            return false;
        }
        if (other.shader_program != this->shader_program) {
            return false;
        }

        auto min_size = std::min<size_t>(
            other.main_surfaces.size(),
            this->main_surfaces.size()
        );
        for (size_t index = 0; index < min_size; index++) {
            if (other.main_surfaces[index] != this->main_surfaces[index]) {
                return false;
            }
        }

        return true;
    }


    InstanceVBO::InstanceVBO(
        ILogger* logger,
        const std::function<void(const Functions::Void&)>& run_gl_action,
        const std::function<void(const std::vector<Surface*>&)>& bind_textures
    ) :
        _logger(logger),
        _run_gl_action(run_gl_action),
        _bind_textures(bind_textures)
    {
        _run_gl_action([this]() {
            glGenBuffers(1, &_handle);
        });
        _run_gl_action([this]() {
            glBindBuffer(GL_ARRAY_BUFFER, _handle);
        });
        _run_gl_action([this]() {
            glBufferData(
                GL_ARRAY_BUFFER,
                CalculateAllocationByteCount(),
                nullptr,
                GL_DYNAMIC_DRAW
            );
        });

        _instances = std::make_unique<InstanceData[]>(CalculateAllocationCapacity());
    }

    InstanceVBO::~InstanceVBO() {
        if (!_has_run_cleanup) {
            _logger->LogWarning("InstanceVBO::CleanUp() function was not called.");
        }
    }

    GLuint InstanceVBO::GetHandle() const {
        return _handle;
    }
    bool InstanceVBO::NeedsPointing() const {
        return _needs_pointing;
    }

    void InstanceVBO::CleanUp() {
        if (_has_run_cleanup) {
            string message = {
                "Tried to call InstanceVBO::CleanUp() twice."
            };
            _logger->LogWarning(message);
            return;
        }

        if (OpenGLUtils::HandleIsSet(_handle)) {
            OpenGLUtils::DeleteVAO(_handle);
            _handle = OpenGLUtils::GetUnsetHandleValue();
        } else {
            string message = {
                "Tried to delete an instance VBO handle that was already unset."
            };
            _logger->LogWarning(message);
        }

        _has_run_cleanup = true;
    }
    void InstanceVBO::Point(
        const RenderContext& render_context,
        BaseHandles* base_handles
    ) {
        GLuint vao = base_handles->GetVAO();
        _run_gl_action([&]() {
            glBindVertexArray(vao);
        });
        _run_gl_action([this]() {
            glBindBuffer(GL_ARRAY_BUFFER, _handle);
        });

        GLuint next_index = 1;
        _run_gl_action([&]() {
            glVertexAttribPointer(
                next_index++,
                3,
                GL_FLOAT,
                GL_FALSE,
                sizeof(InstanceData),
                (void*)offsetof(InstanceData, ox)
            );
        });
        _run_gl_action([&]() {
            glVertexAttribPointer(
                next_index++,
                2,
                GL_FLOAT,
                GL_FALSE,
                sizeof(InstanceData),
                (void*)offsetof(InstanceData, w)
            );
        });
        _run_gl_action([&]() {
            glVertexAttribPointer(
                next_index++,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(InstanceData),
                (void*)offsetof(InstanceData, ux)
            );
        });
        _run_gl_action([&]() {
            glVertexAttribPointer(
                next_index++,
                4,
                GL_FLOAT,
                GL_FALSE,
                sizeof(InstanceData),
                (void*)offsetof(InstanceData, r)
            );
        });

        for (GLuint index = 1; index <= 4; index++) {
            _run_gl_action([&]() { glEnableVertexAttribArray(index); });
            _run_gl_action([&]() { glVertexAttribDivisor(index, 1); });
        }

        _run_gl_action([]() {
            glBindVertexArray(0);
        });
        _run_gl_action([]() {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        });
        _needs_pointing = false;
    }
    void InstanceVBO::ClearQueue() {
        _instance_count = 0;
    }
    void InstanceVBO::QueueInstance(const InstanceData& instance) {
        _instances[_instance_count++] = instance;
        while (_instance_count >= CalculateAllocationCapacity()) {
            Reallocate();
        }
    }
    size_t InstanceVBO::UploadInstances(BaseHandles* base_handles) {
        // return value: the amount of instances that were actually uploaded
        if (_instance_count == 0) {
            return 0;
        }
        _run_gl_action([&]() {
            glBindVertexArray(base_handles->GetVAO());
        });
        _run_gl_action([this]() {
            glBindBuffer(GL_ARRAY_BUFFER, _handle);
        });

#if COMPILE_CONFIG_DEBUG
        if (!glIsBuffer(_handle)) {
            string message = {
                "InstanceVBO::_handle is not an OpenGL buffer. Has it been deleted?"
            };
            _logger->LogWarning(message);
            return 0;
        }
#endif

        auto safe_size = [&, this]() {
            size_t new_size = CalculateAllocationByteCount();

#if COMPILE_CONFIG_DEBUG
            GLint old_size = 0;
            glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &old_size);

            if (new_size != old_size) {
                auto message = std::format(
                    "Resized InstanceVBO::_handle from size {} to {}.",
                    old_size,
                    new_size
                );
                _logger->LogInfo(message);
            }
#endif

            return new_size;
        }();

        _run_gl_action([&]() {
            glBufferData(
                GL_ARRAY_BUFFER,
                safe_size,
                nullptr,
                GL_DYNAMIC_DRAW
            );
        });

        size_t required_size = CalculateRequiredByteCount();

#if COMPILE_CONFIG_DEBUG
        {
        GLint size = 0;
        glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);

        if (size < required_size) {
            auto message = std::format(
                "InstanceVBO::_handle's size {} is less "
                "than the required size {}. Did it get resized? "
                "Size difference is {}.",
                size,
                required_size,
                required_size - size
            );
            _logger->LogWarning(message);
            return 0;
        }
        }
#endif

        _run_gl_action([&, this]() {
            glBufferSubData(
                GL_ARRAY_BUFFER,
                0, required_size,
                _instances.get()
            );
        });
        _needs_pointing = true;
        return _instance_count;
    }
    void InstanceVBO::SendDrawCommands(
        OpacityMode opacity_mode,
        BaseHandles* base_handles,
        GLuint shader_program,
        const std::vector<Surface*>& main_surfaces
    ) {
        GLuint base_vao = base_handles->GetVAO();
        _run_gl_action([&]() {
            glBindVertexArray(base_vao);
        });

        _run_gl_action([this]() {
            glBindBuffer(GL_ARRAY_BUFFER, _handle);
        });

        GLuint base_ebo = base_handles->GetEBO();
        _run_gl_action([&]() {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, base_ebo);
        });

        _run_gl_action([&]() {
            glUseProgram(shader_program);
        });

        _bind_textures(main_surfaces);

        _run_gl_action([this]() {
            glDrawElementsInstanced(
                GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0,
                _instance_count
            );
        });

        _run_gl_action([]() {
            glBindVertexArray(0);
        });
        _run_gl_action([]() {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        });
        _run_gl_action([]() {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        });
        _run_gl_action([]() {
            glUseProgram(0);
        });
    }

    void InstanceVBO::Reallocate() {
        static_assert(std::is_trivially_copyable_v<InstanceData>);

        size_t old_size = CalculateAllocationByteCount();

        _resize_count++;
        size_t new_size = CalculateAllocationByteCount();

        if (new_size > old_size) {
            _instances = [&, this]() {
                size_t new_instance_count = CalculateAllocationCapacity();
                auto old_instances = _instances.get();
                auto new_instances = std::make_unique_for_overwrite<InstanceData[]>(new_instance_count);

                size_t end_index = 0;
                if (old_instances) {
                    std::memcpy(
                        static_cast<void*>(new_instances.get()),
                        static_cast<void*>(old_instances),
                        old_size
                    );
                    end_index = old_size;
                }

                size_t memset_length = new_size - end_index;
                void* memset_start = Memory::AdvancePtr(new_instances.get(), end_index);
                std::memset(memset_start, 0, memset_length);

                return new_instances;
            }();
        }

        _needs_pointing = true;
    }

    size_t InstanceVBO::CalculateResizeMultiplier() const {
        float resize_count = static_cast<float>(_resize_count);
        return static_cast<size_t>(std::pow(STEP, resize_count));
    }
    size_t InstanceVBO::CalculateRequiredByteCount() const {
        return _instance_count * sizeof(InstanceData);
    }
    size_t InstanceVBO::CalculateAllocationByteCount() const {
        return CalculateAllocationCapacity() * sizeof(InstanceData);
    }
    size_t InstanceVBO::CalculateAllocationCapacity() const {
        return START_INSTANCE_COUNT * CalculateResizeMultiplier();
    }


    BaseHandles::BaseHandles(
        ILogger* logger,
        const std::function<void(const Functions::Void&)>& run_gl_action,
        const std::vector<float>& vertices,
        const std::vector<GLuint>& indices
    ) :
        _logger(logger),
        _run_gl_action(run_gl_action)
    {
        {
            _run_gl_action([this]() {
                glGenVertexArrays(1, &_vao);
            });
            _run_gl_action([this]() {
                glBindVertexArray(_vao);
            });
        }
        {
            _run_gl_action([this]() {
                glGenBuffers(1, &_vbo);
            });
            _run_gl_action([this]() {
                glBindBuffer(GL_ARRAY_BUFFER, _vbo);
            });
            _run_gl_action([&]() {
                glBufferData(
                    GL_ARRAY_BUFFER,
                    vertices.size() * sizeof(vertices[0]),
                    static_cast<const void*>(vertices.data()),
                    GL_STATIC_DRAW
                );
            });
        }
        {
            _run_gl_action([this]() {
                glGenBuffers(1, &_ebo);
            });
            _run_gl_action([this]() {
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
            });
            _run_gl_action([&]() {
                glBufferData(
                    GL_ELEMENT_ARRAY_BUFFER,
                    indices.size() * sizeof(indices[0]),
                    static_cast<const void*>(indices.data()),
                    GL_STATIC_DRAW
                );
            });
        }
        {
            _run_gl_action([]() {
                glBindVertexArray(0);
            });
            _run_gl_action([]() {
                glBindBuffer(GL_ARRAY_BUFFER, 0);
            });
            _run_gl_action([]() {
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
            });
        }
    }

    BaseHandles::~BaseHandles() {
        if (!_has_run_cleanup) {
            _logger->LogWarning("BaseHandles::CleanUp() function was not called.");
        }
    }

    GLuint BaseHandles::GetVAO() const {
        return _vao;
    }
    GLuint BaseHandles::GetVBO() const {
        return _vbo;
    }
    GLuint BaseHandles::GetEBO() const {
        return _ebo;
    }
    bool BaseHandles::NeedsPointing() const {
        return _needs_pointing;
    }

    void BaseHandles::BindInstanceVBO(InstanceVBO* instance_vbo) {
        _run_gl_action([this]() {
            glBindVertexArray(_vao);
        });
        _run_gl_action([&]() {
            glBindBuffer(GL_ARRAY_BUFFER, instance_vbo->GetHandle());
        });
    }
    void BaseHandles::Point(
        const RenderContext& render_context,
        BaseHandles* base_handles
    ) {
        _run_gl_action([&]() {
            glBindVertexArray(_vao);
        });
        _run_gl_action([&]() {
            glBindBuffer(GL_ARRAY_BUFFER, _vbo);
        });

        _run_gl_action([]() {
            glVertexAttribPointer(
                0, 2, GL_FLOAT, GL_FALSE,
                2 * sizeof(float), (void*)0
            );
        });
        _run_gl_action([]() {
            glEnableVertexAttribArray(0);
        });
        _run_gl_action([]() {
            glVertexAttribDivisor(0, 0);
        });

        _run_gl_action([]() {
            glBindVertexArray(0);
        });
        _run_gl_action([]() {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
        });

        _needs_pointing = false;
    }
    void BaseHandles::CleanUp() {
        if (_has_run_cleanup) {
            string message = {
                "Tried to run BaseHandles::CleanUp() when it was already cleaned up."
            };
            _logger->LogWarning(message);
            return;
        }

        if (OpenGLUtils::HandleIsSet(_vao)) {
            OpenGLUtils::DeleteVAO(_vao);
            _vao = OpenGLUtils::GetUnsetHandleValue();
        } else {
            string message = {
                "Tried to delete a base VAO that was already unset."
            };
            _logger->LogWarning(message);
        }
        if (OpenGLUtils::HandleIsSet(_vbo)) {
            OpenGLUtils::DeleteVAO(_vbo);
            _vbo = OpenGLUtils::GetUnsetHandleValue();
        } else {
            string message = {
                "Tried to delete a base VBO that was already unset."
            };
            _logger->LogWarning(message);
        }
        if (OpenGLUtils::HandleIsSet(_ebo)) {
            OpenGLUtils::DeleteVAO(_ebo);
            _ebo = OpenGLUtils::GetUnsetHandleValue();
        } else {
            string message = {
                "Tried to delete a base EBO that was already unset."
            };
            _logger->LogWarning(message);
        }

        _has_run_cleanup = true;
    }


    RenderContextManager::RenderContextManager(
        ILogger* logger,
        const std::function<void(const Functions::Void&)>& run_gl_action,
        const std::function<void(const std::vector<Surface*>&)>& bind_textures
    ) :
        _logger(logger),
        _run_gl_action(run_gl_action),
        _bind_textures(bind_textures)
    {

    }

    RenderContextManager::~RenderContextManager() {
        if (!_has_run_cleanup) {
            string message = {
                "RenderContextManager::CleanUp() function was not called."
            };
            _logger->LogWarning(message);
        }
    }

    void RenderContextManager::CleanUp() {
        if (_has_run_cleanup) {
            string message = {
                "Tried to run RenderContextManager::CleanUp() twice."
            };
            _logger->LogWarning(message);
            return;
        }

        for (auto& iter : _map) {
            iter.second.transparent_base_handles->CleanUp();
            iter.second.opaque_base_handles->CleanUp();
            iter.second.transparent_instance_vbo->CleanUp();
            iter.second.opaque_instance_vbo->CleanUp();
        }

        _has_run_cleanup = true;
    }
    const std::unordered_map<RenderContext, InstanceHandles>* RenderContextManager::GetMap() const{
        return &_map;
    }
    InstanceHandles* RenderContextManager::Fetch(const RenderContext& render_context) {
        if constexpr (!ENABLED) {
            return nullptr;
        }

        {
        auto search = _map.find(render_context);
        if (Found(_map, search)) {
            return &search->second;
        }
        }

        _map.insert({
            render_context, InstanceHandles{
                std::make_unique<BaseHandles>(
                      _logger,
                      _run_gl_action,
                      std::vector<float>(Renderer::VERTICES.cbegin(), Renderer::VERTICES.cend()),
                      std::vector<GLuint>(Renderer::INDICES.cbegin(), Renderer::INDICES.cend())
                ),
                std::make_unique<BaseHandles>(
                      _logger,
                    _run_gl_action,
                    std::vector<float>(Renderer::VERTICES.cbegin(), Renderer::VERTICES.cend()),
                    std::vector<GLuint>(Renderer::INDICES.cbegin(), Renderer::INDICES.cend())
                ),
                std::make_unique<InstanceVBO>(_logger, _run_gl_action, _bind_textures),
                std::make_unique<InstanceVBO>(_logger, _run_gl_action, _bind_textures)
            }
        });
        {
        auto search = _map.find(render_context);
        if (Found(_map, search)) {
            return &search->second;
        }
        return nullptr;
        }
    }


    Renderer::Renderer(Window* window, ILogger* logger) :
        _window(window),
        _logger(logger),
        _shader_manager(std::make_unique<ShaderManager>(
            [&](const Functions::Void& action) {
                RunGLAction(action);
            }, _logger)
        ),
        _render_context_manager(std::make_unique<RenderContextManager>(
            _logger,
            [&](const Functions::Void& action) {
                RunGLAction(action);
            },
            [&](const std::vector<Surface*>& surfaces) {
                BindTextures(surfaces);
            }
        )) {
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
        _shader_manager->CleanUp();
        _render_context_manager->CleanUp();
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
        OpacityMode opacity_mode,
        size_t shader_program_id,
        Math::Rect2f destination,
        Math::Rect2f camera_rect,
        float camera_rotation,
        float z_axis,
        float alpha,
        float secondary_alpha,
        float rotation
    ) {
        auto check_opacity_mode = [&]() {
            return
                opacity_mode == OpacityMode::Transparent ||
                opacity_mode == OpacityMode::Opaque;
        };
        if (!check_opacity_mode()) {
            _logger->LogWarning("Unable to draw surface: Invalid OpacityMode enum value.");
            return;
        }

        auto collision = Math::CollideRectangles(
            destination, camera_rect,
            -rotation, -camera_rotation
        );
        if (!collision) {
            return;
        }
        auto first_surface = surfaces.at(0);
        auto uv_coords = first_surface->CalculateUVCoordinates();

        auto draw_with_instancing = [&](
            const RenderContext& render_context,
            InstanceHandles* instance_handles
        ) {
            auto instance_data = CalculateInstanceData(
                destination,
                uv_coords,
                z_axis,
                alpha,
                secondary_alpha,
                rotation
            );

            auto [instance_vbo, base_handles] = [&, this]() {
                if (opacity_mode == OpacityMode::Transparent) {
                    return std::make_tuple<InstanceVBO*, BaseHandles*>(
                        instance_handles->transparent_instance_vbo.get(),
                        instance_handles->transparent_base_handles.get()
                    );
                }
                else if (opacity_mode == OpacityMode::Opaque) {
                    return std::make_tuple<InstanceVBO*, BaseHandles*>(
                        instance_handles->opaque_instance_vbo.get(),
                        instance_handles->opaque_base_handles.get()
                    );
                }
                else {
                    return std::make_tuple<InstanceVBO*, BaseHandles*>(nullptr, nullptr);
                }
            }();
            if (!instance_vbo || !base_handles) {
                string message = {
                    "Unable to draw surface: "
                    "The InstanceVBO or BaseHandles object(s) are nullptr."
                };
                _logger->LogWarning(message);
                return;
            }

            if (base_handles->NeedsPointing()) {
                base_handles->Point(render_context, base_handles);
            }
            instance_vbo->QueueInstance(instance_data);
        };

        auto draw_without_instancing = [&](const RenderContext& render_context) {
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
            SendSurfaceDrawCommands(
                surfaces,
                render_context.opacity_mode,
                render_context.shader_program
            );
        };

        GLuint shader_program = _shader_manager->GetShaderProgram(shader_program_id);
        auto render_context = RenderContext(
            opacity_mode,
            surfaces,
            shader_program
        );
        auto instance_handles = _render_context_manager->Fetch(render_context);

        if (instance_handles) {
            draw_with_instancing(render_context, instance_handles);
        }
        else {
            draw_without_instancing(render_context);
        }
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

        SendInstancedDrawCommands(OpacityMode::Transparent);
        SendInstancedDrawCommands(OpacityMode::Opaque);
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
        return _shader_manager.get();
    }

    void Renderer::RunGLAction(const Functions::Void& action) {
        action();
#if COMPILE_CONFIG_DEBUG
        const GLenum err = glGetError();
        if (err != GL_NO_ERROR) {
            string message = std::format(
                "GLAD error occurred: code {}",
                static_cast<int>(err)
            );
            _logger->LogError(message);
        }
#endif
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

    InstanceData Renderer::CalculateInstanceData(
        Math::Rect2f destination,
        Math::Rect2f uv_coordinates,
        float z_axis,
        float alpha,
        float secondary_alpha,
        float rotation
    ) {
        const Math::Rect2f& dest = destination;
        const Math::Rect2f& uv = uv_coordinates;
        constexpr float HALF = 0.5f;

        const float r = 1, g = 1, b = 1, a = alpha;

        std::array<float, 3> optional_data = {};

        return {
            dest.left_x + (dest.w / 2.0f),
            dest.top_y + (dest.h / 2.0f),
            z_axis, dest.w, dest.h,
            uv.left_x, uv.top_y, uv.w, uv.h,
            r, g, b, a,
            optional_data
        };
    }

    void Renderer::BindTextures(const std::vector<Surface*>& surfaces) {
        for (size_t index = 0; index < surfaces.size(); index++) {
            auto surface = surfaces.at(index);
            GLuint texture = surface->GetTexture();

            RunGLAction([&]() {
                glActiveTexture(GL_TEXTURE0 + index);
            });
            RunGLAction([&]() {
                glBindTexture(GL_TEXTURE_2D, texture);
            });
        }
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

    void Renderer::SendSurfaceDrawCommands(
        const std::vector<ReferentialSurface*>& surfaces,
        OpacityMode opacity_mode,
        GLuint shader_program
    ) {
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

        if (opacity_mode == OpacityMode::Transparent) {
            // StartDrawingTransparents();
        }
        else if (opacity_mode == OpacityMode::Opaque) {
            // StartDrawingOpaques();
        }
        else {
            string message = {
                "Unable to draw surface: "
                "Invalid enum value for OpacityMode argument."
            };
            _logger->LogWarning(message);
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

        RunGLAction([&]() {
            glUseProgram(shader_program);
        });

        auto main_surfaces = GraphicsUtils::RemoveDuplicateMainSurfaces(surfaces);
        BindTextures(main_surfaces);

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

    void Renderer::SendInstancedDrawCommands(OpacityMode opacity_mode) {
        auto draw_transparents = [&, this]() {
            // StartDrawingTransparents();
            auto map = _render_context_manager->GetMap();
            for (auto& iter : *map) {
                auto [instance_vbo, base_handles] = [&]() {
                    return std::make_tuple<InstanceVBO*, BaseHandles*>(
                        iter.second.transparent_instance_vbo.get(),
                        iter.second.transparent_base_handles.get()
                    );
                }();

                auto& render_context = iter.first;
                size_t instance_count = instance_vbo->UploadInstances(base_handles);

                if (instance_vbo->NeedsPointing()) {
                    instance_vbo->Point(render_context, base_handles);
                }

                if (instance_count) {
                    instance_vbo->SendDrawCommands(
                        opacity_mode,
                        base_handles,
                        render_context.shader_program,
                        render_context.main_surfaces
                    );
                }
                instance_vbo->ClearQueue();
            }
        };

        auto draw_opaques = [&, this]() {
            // StartDrawingOpaques();
            auto map = _render_context_manager->GetMap();
            for (auto& iter : *map) {
                auto [instance_vbo, base_handles] = [&]() {
                    return std::make_tuple<InstanceVBO*, BaseHandles*>(
                        iter.second.opaque_instance_vbo.get(),
                        iter.second.opaque_base_handles.get()
                    );
                }();

                auto& render_context = iter.first;
                if (instance_vbo->NeedsPointing()) {
                    instance_vbo->Point(render_context, base_handles);
                }

                size_t instance_count = instance_vbo->UploadInstances(base_handles);
                if (instance_count) {
                    auto& render_context = iter.first;
                    instance_vbo->SendDrawCommands(
                        opacity_mode,
                        base_handles,
                        render_context.shader_program,
                        render_context.main_surfaces
                    );
                }
                instance_vbo->ClearQueue();
            }
        };

        if (opacity_mode == OpacityMode::Transparent) {
            draw_transparents();
        }
        else if (opacity_mode == OpacityMode::Opaque) {
            draw_opaques();
        }
    }
}