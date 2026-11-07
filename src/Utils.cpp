#include "Utils.hpp"

#include <spng.h>
#include <boost/filesystem.hpp>
#include <locale>
#include <codecvt>
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>
#include <cmath>

namespace Magdalene {
    namespace fs = boost::filesystem;

    namespace Math {
        Vector2f Vector2i::ToVector2f() const {
            return { static_cast<float>(x), static_cast<float>(y) };
        }


        Vector2f Vector2f::Rotate(float angle) {
            float c = cosf(angle), s = sinf(angle);
            return { (x * c) - (y * s), (x * s) + (y * c) };
        }

        float Vector2f::Dot(Vector2f other) {
            return (x * other.x) + (y * other.y);
        }


        Size2f Size2i::ToSize2f() const {
            return { static_cast<float>(w), static_cast<float>(h) };
        }


        Rect2f Rect2i::ToRect2f() const {
            return {
                static_cast<float>(left_x), static_cast<float>(top_y),
                static_cast<float>(w), static_cast<float>(h)
            };
        }


        std::array<Vector2f, 4> Rect2f::GetCorners(float angle) {
            Vector2f center{ left_x + (w / 2.0f), top_y + (h / 2.0f) };

            Vector2f half_right = Vector2f{ w / 2.0f, 0 }.Rotate(angle);
            Vector2f half_top = Vector2f{ 0, h / 2.0f }.Rotate(angle);

            return std::array<Vector2f, 4> {
                Vector2f { center.x - half_right.x - half_top.x, center.y - half_right.y - half_top.y }, // Top-Left
                Vector2f { center.x + half_right.x - half_top.x, center.y + half_right.y - half_top.y }, // Top-Right
                Vector2f { center.x + half_right.x + half_top.x, center.y + half_right.y + half_top.y }, // Bottom-Right
                Vector2f { center.x - half_right.x + half_top.x, center.y - half_right.y + half_top.y }  // Bottom-Left
            };
        }

        std::array<float, 2> Rect2f::ProjectCorners(Vector2f axis, float angle) {
            auto corners = GetCorners(angle);
            float initial = corners[0].Dot(axis);
            float min_val = initial, max_val = initial;

            for (size_t index = 1; index < 4; index++) {
                float projection = corners[index].Dot(axis);

                min_val = std::min(min_val, projection);
                max_val = std::max(max_val, projection);
            }

            return { min_val, max_val };
        }


        bool RectangleIntervalsOverlap(
            float min_a, float max_a,
            float min_b, float max_b
        ) {
            // get whether rectangle intervals overlap
            // using the Separating Axis Theorem
            if (max_a < min_b || max_b < min_a) {
                return false;
            }
            return true;
        }

        bool CollideRectangles(Rect2i left, Rect2i right) {
            if (left.left_x + left.w < right.left_x) {
                return false;
            }
            if (left.left_x > right.left_x + right.w) {
                return false;
            }
            if (left.top_y + left.h < right.top_y) {
                return false;
            }
            if (left.top_y > right.top_y + right.h) {
                return false;
            }

            return true;
        }
        bool CollideRectangles(Rect2f left, Rect2f right) {
            if (left.left_x + left.w < right.left_x) {
                return false;
            }
            if (left.left_x > right.left_x + right.w) {
                return false;
            }
            if (left.top_y + left.h < right.top_y) {
                return false;
            }
            if (left.top_y > right.top_y + right.h) {
                return false;
            }

            return true;
        }

        bool CollideRectangles(
            Rect2f a_rect, Rect2f b_rect,
            float a_angle, float b_angle
        ) {
            std::array<Vector2f, 4> axes = {
                Vector2f{ 1, 0 }.Rotate(a_angle),
                Vector2f{ 0, 1 }.Rotate(a_angle),
                Vector2f{ 1, 0 }.Rotate(b_angle),
                Vector2f{ 0, 1 }.Rotate(b_angle)
            };

            auto intervals_overlap = [](
                float min_a, float max_a,
                float min_b, float max_b
            ) {
                return (min_a <= max_b) && (min_b <= max_a);
            };

            for (size_t index = 0; index < 4; index++) {
                auto [min_a, max_a] = a_rect.ProjectCorners(axes[index], a_angle);
                auto [min_b, max_b] = b_rect.ProjectCorners(axes[index], b_angle);

                if (!intervals_overlap(min_a, max_a, min_b, max_b)) {
                    return false;
                }
            }
            return true;
        }
    }
    namespace Strings {
        wstring StringToWideString(const string& value) {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            return converter.from_bytes(value);
        }
    }
    namespace Assets {
        optional<string> LoadText(const string& string_path, ILogger* logger) {
            fs::path path(string_path);

            if (!fs::exists(path)) {
                string message = std::format(
                    "unable to load file at \"{}\": path does not exist on system.",
                    string_path
                );
                logger->LogWarning(message);
                return std::nullopt;
            }

            if (!fs::is_regular_file(path)) {
                string message = std::format(
                    "unable to load file at \"{}\": "
                    "path represents something other than a file.",
                    string_path
                );
                logger->LogWarning(message);
                return std::nullopt;
            }

            std::ifstream stream(string_path);
            if (stream.bad()) {
                string message = std::format(
                    "unable to load file at \"{}\": "
                    "an irrecoupable error occurred.",
                    string_path
                );
                return std::nullopt;
            }

            std::ostringstream builder;
            builder << stream.rdbuf();
            stream.close();
            return builder.str();
        }

        optional<Image> LoadPNG(const string& string_path, ILogger* logger) {
            Math::Colour4i* pixels = { };
            Image result;
            int width = 0, height = 0;
            int code = 0;

            fs::path path(string_path);

            if (!fs::exists(path)) {
                string message = std::format(
                    "unable to load file at \"{}\": path does not exist on system.",
                    string_path
                );
                logger->LogWarning(message);
                return std::nullopt;
            }

            if (!fs::is_regular_file(path)) {
                string message = std::format(
                    "unable to load file at \"{}\": "
                    "path represents something other than a file.",
                    string_path
                );
                logger->LogWarning(message);
                return std::nullopt;
            }

            spng_ctx* const context = spng_ctx_new(0);
            if (!context) {
                logger->LogError("unable to create spng context.");
                return std::nullopt;
            }

            FILE* const handle = fopen(path.c_str(), "rb");
            if (!handle) {
                string message = std::format(
                    "unable to read PNG file at path \"{}\".",
                    string_path
                );
                logger->LogWarning(message);
                return std::nullopt;
            }

            code = spng_set_png_file(context, handle);
            if (code) {
                logger->LogWarning("unable to set png file in spng.");
                fclose(handle);
                return std::nullopt;
            }

            // this is apparently the thing that contains
            // the dimensions, for some reason
            struct spng_ihdr ihdr = { 0 };
            code = spng_get_ihdr(context, &ihdr);
            if (code) {
                const string message = std::format(
                    "unable to parse PNG file IHDR at path \"{}\".",
                    string_path
                );
                logger->LogWarning(message);
                fclose(handle);
                return std::nullopt;
            }

            width = ihdr.width;
            height = ihdr.height;

            size_t output_size = (size_t)width * (size_t)height * sizeof(Math::Colour4i);
            pixels = new Math::Colour4i[output_size / sizeof(Math::Colour4i)];
            if (!pixels) {
                logger->LogError("unable to allocate memory.");
                fclose(handle);
                return std::nullopt;
            }

            code = spng_decode_image(
                context,
                pixels,
                output_size,
                SPNG_FMT_RGBA8, 0
            );
            if (code) {
                const string message = std::format(
                    "unable to decode png file pixels at path \"{}\".",
                    string_path
                );
                logger->LogWarning(message);
                fclose(handle);
                return std::nullopt;
            }

            spng_ctx_free(context);
            fclose(handle);

            result.pixels = unique_ptr<Math::Colour4i[]>(pixels);
            result.size = Math::Size2i{ width, height };
            return result;
        }
    }
    namespace OpenGLUtils {
        GLuint GetUnsetHandleValue() {
            return std::numeric_limits<GLuint>::max();
        }

        bool HandleIsSet(GLuint handle) {
            return handle != GetUnsetHandleValue();
        }
        bool HandleIsUnset(GLuint handle) {
            return handle == GetUnsetHandleValue();
        }

        void DeleteVAO(GLuint handle) {
            glBindVertexArray(0);
            glDeleteVertexArrays(1, &handle);
        }
        void DeleteVBO(GLuint handle) {
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glDeleteBuffers(1, &handle);
        }
        void DeleteEBO(GLuint handle) {
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
            glDeleteBuffers(1, &handle);
        }
    }

    void ILogger::LogInfo(const string& message) {
        auto wide = Strings::StringToWideString(message);
        LogInfo(wide);
    }
    void ILogger::LogWarning(const string& message) {
        auto wide = Strings::StringToWideString(message);
        LogWarning(wide);
    }
    void ILogger::LogError(const string& message) {
        auto wide = Strings::StringToWideString(message);
        LogError(wide);
    }

    void ConsoleLogger::LogInfo(const wstring& message) {
        std::wcout << "Magdalene INFO:    " << message << '\n';
    }
    void ConsoleLogger::LogWarning(const wstring& message) {
        std::wcerr << "Magdalene WARNING: " << message << '\n';
    }
    void ConsoleLogger::LogError(const wstring& message) {
        std::wcerr << "Magdalene ERROR:   " << message << '\n';
    }
}