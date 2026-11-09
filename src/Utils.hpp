#pragma once

#include <functional>
#include <string>
#include <optional>
#include <cstdint>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <memory>

#ifdef _DEBUG
#define COMPILE_CONFIG_DEBUG _DEBUG
#else
#define COMPILE_CONFIG_DEBUG 0
#endif

namespace Magdalene {
    using std::string, std::wstring;
    using std::optional;
    using std::unique_ptr;

    struct ILogger;

    namespace Math {
        struct Vector2f;
        struct Size2f;
        struct Rect2f;

        struct Vector2i {
            int x, y;

            Vector2f ToVector2f() const;
        };
        struct Vector2f {
            float x, y;

            Vector2f Rotate(float angle);
            float Dot(Vector2f other);
        };
        struct Size2i {
            int w, h;

            Size2f ToSize2f() const;
        };
        struct Size2f {
            float w, h;
        };
        struct Rect2i {
            int left_x, top_y, w, h;

            Rect2f ToRect2f() const;
        };
        struct Rect2f {
            float left_x, top_y, w, h;

            std::array<Vector2f, 4> GetCorners(float angle);
            std::array<float, 2> ProjectCorners(Vector2f axis, float angle);
        };
        struct Colour4i {
            uint8_t r, g, b, a;
        };

        bool RectangleIntervalsOverlap(
            float min_a, float max_a,
            float min_b, float max_b
        );
        bool CollideRectangles(Rect2i left, Rect2i right);
        bool CollideRectangles(Rect2f left, Rect2f right);
        bool CollideRectangles(
            Rect2f a_rect, Rect2f b_rect,
            float a_angle, float b_angle
        );
    }
    namespace Strings {
        wstring StringToWideString(const string& value);
    }
    namespace Functions {
        typedef std::function<void()> Void;
    }
    namespace Assets {
        struct Image {
            unique_ptr<Math::Colour4i[]> pixels = nullptr;
            Math::Size2i size;
        };

        optional<string> LoadText(const string& string_path, ILogger* logger);
        optional<Image> LoadPNG(const string& path, ILogger* logger);
    }
    namespace OpenGLUtils {
        GLuint GetUnsetHandleValue();

        bool HandleIsSet(GLuint handle);
        bool HandleIsUnset(GLuint handle);

        void DeleteVAO(GLuint handle);
        void DeleteVBO(GLuint handle);
        void DeleteEBO(GLuint handle);
    }
    namespace Memory {
        template <typename T>
        void* AdvancePtr(T* ptr, size_t bytes) noexcept {
            auto byte_ptr = reinterpret_cast<std::byte*>(ptr);
            return static_cast<void*>(byte_ptr + bytes);
        }

        template <typename T>
        const void* AdvancePtr(const T* ptr, size_t bytes) noexcept {
            auto byte_ptr = reinterpret_cast<const std::byte*>(ptr);
            return static_cast<const void*>(byte_ptr + bytes);
        }
    }

    bool Found(const auto& container, const auto& search) {
        return search != container.cend();
    }

    struct ILogger {
        virtual void LogInfo(const wstring& message) = 0;
        virtual void LogWarning(const wstring& message) = 0;
        virtual void LogError(const wstring& message) = 0;

        void LogInfo(const string& message);
        void LogWarning(const string& message);
        void LogError(const string& message);
    };

    struct ConsoleLogger : public ILogger {
        void LogInfo(const wstring& message) override;
        void LogWarning(const wstring& message) override;
        void LogError(const wstring& message) override;
    };
}