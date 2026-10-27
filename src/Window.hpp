#pragma once

#define GLFW_DLL

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <optional>

#include "Utils.hpp"

namespace Magdalene {
    struct Window {
        Window(
            ILogger* logger,
            const string& title,
            Math::Size2i size,
            const Functions::Void& quit_function
        );
        ~Window();

        void OnProgramExit();
        void OnFrameBegin();
        void OnFrameEnd();

        GLFWwindow* GetPointer();
        Math::Vector2i GetPosition() const;
        Math::Size2i GetSize() const;

        void SetPosition(const Math::Vector2i value);
        void SetSize(const Math::Size2i value);
        void SetResizeable();
        void SetUnresizeable();
        void SetCentered();

    private:
        void UpdateSizeCache();
        void RunGLFWAction(const Functions::Void& action) const;

        inline auto RunGLFWFunction(const auto& function) const {
            auto result = function();
            const char* error = nullptr;
            if (glfwGetError(&error) != GLFW_NO_ERROR) {
                auto copy = string(error);
                _logger->LogError(copy);
            }
            return result;
        }

        ILogger* _logger = nullptr;
        GLFWwindow* _pointer = nullptr;
        optional<Math::Vector2i> _size_cache = std::nullopt;
        Functions::Void _quit_function = {};

#if COMPILE_CONFIG_DEBUG
        bool _has_called_on_program_exit = false;
        bool _has_called_on_frame_begin = false;
        bool _has_called_on_frame_end = false;
#endif
    };
}