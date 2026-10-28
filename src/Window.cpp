#include "Window.hpp"

namespace Magdalene {
    Window::Window(
        ILogger* logger,
        const string& title,
        Math::Size2i size,
        const Functions::Void& quit_function
    ) :
        _logger(logger),
        _quit_function(quit_function) {
        RunGLFWAction([]() {
            glfwInit();
        });
        // maximum compatibility since 2008
        RunGLFWAction([]() {
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        });
        RunGLFWAction([]() {
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        });
        // this is to make renderdoc work (kind of)
        RunGLFWAction([]() {
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        });
        RunGLFWAction([&]() {
            _pointer = glfwCreateWindow(
                size.w,
                size.h,
                title.c_str(),
                nullptr,
                nullptr
            );
        });
        RunGLFWAction([&]() {
            glfwMakeContextCurrent(_pointer);
        });
    }

    Window::~Window() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that OnProgramExit was called.
        if (!_has_called_on_program_exit) {
            wstring message = {
                L"unable to confirm that Window::OnProgramExit was called. "
                L"program exit may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif
    }

    void Window::OnProgramExit() {
        RunGLFWAction([this]() {
            glfwDestroyWindow(_pointer);
        });
        RunGLFWAction([]() {
            glfwTerminate();
        });

        #if COMPILE_CONFIG_DEBUG
        _has_called_on_program_exit = true;
        #endif
    }

    void Window::OnFrameBegin() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that OnFrameEnd was called.
        if (!_has_called_on_frame_end) {
            wstring message = {
                L"unable to confirm that Window::OnFrameEnd was called. "
                L"update may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif

        _size_cache = std::nullopt;
        glfwSwapBuffers(_pointer);
        glfwPollEvents();

        #if COMPILE_CONFIG_DEBUG
        _has_called_on_frame_begin = true;
        _has_called_on_frame_end = false;
        #endif
    }

    void Window::OnFrameEnd() {
        #if COMPILE_CONFIG_DEBUG
        // run a check to make sure that OnFrameBegin was called.
        if (!_has_called_on_frame_begin) {
            wstring message = {
                L"unable to confirm that Window::OnFrameBegin was called. "
                L"update may be incomplete."
            };
            _logger->LogWarning(message);
        }
        #endif

        auto should_close = RunGLFWFunction([this]() {
            return glfwWindowShouldClose(_pointer);
        });
        if (should_close) {
            _quit_function();
        }

        #if COMPILE_CONFIG_DEBUG
        _has_called_on_frame_end = true;
        _has_called_on_frame_begin = false;
        #endif
    }

    Math::Size2i Window::GetSize() {
        if (!_size_cache) {
            UpdateSizeCache();
        }
        return *_size_cache;
    }

    void Window::UpdateSizeCache() {
        Math::Size2i result = {};
        RunGLFWAction([&, this]() {
            glfwGetWindowSize(
                _pointer,
                &result.w,
                &result.h
            );
        });
        _size_cache = result;
    }

    void Window::RunGLFWAction(const Functions::Void& action) const {
        action();
        const char* error = nullptr;
        if (glfwGetError(&error) != GLFW_NO_ERROR) {
            auto copy = string(error);
            _logger->LogError(copy);
        }
    }
}