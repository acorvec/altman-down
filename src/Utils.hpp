#pragma once

#include <functional>
#include <string>
#include <optional>

#ifdef _DEBUG
#define COMPILE_CONFIG_DEBUG _DEBUG
#else
#define COMPILE_CONFIG_DEBUG 0
#endif

namespace Magdalene {
    using std::string, std::wstring;
    using std::optional;

    namespace Math {
        struct Vector2i {
            int x, y;
        };
        struct Vector2f {
            float x, h;
        };
        struct Size2i {
            int w, h;
        };
        struct Rect2i {
            int x, y, w, h;
        };
        struct Rect2f {
            float x, y, w, h;
        };
    }
    namespace Strings {
        wstring StringToWideString(const string& value);
    }
    namespace Functions {
        typedef std::function<void()> Void;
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