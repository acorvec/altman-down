#include "Utils.hpp"

#include <locale>
#include <codecvt>
#include <iostream>

namespace Magdalene {
    namespace Strings {
        wstring StringToWideString(const string& value) {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            return converter.from_bytes(value);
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