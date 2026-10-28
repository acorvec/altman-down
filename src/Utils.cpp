#include "Utils.hpp"

#include <spng.h>
#include <boost/filesystem.hpp>
#include <locale>
#include <codecvt>
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>

namespace Magdalene {
    namespace fs = boost::filesystem;

    namespace Math {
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