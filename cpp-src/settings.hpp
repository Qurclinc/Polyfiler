#pragma once

#include <string>
#include <filesystem>

#ifdef _WIN32
    #define OS false
#elif defined(__linux__)
    #define OS true
#endif


namespace settings {
    extern std::filesystem::path BASE_DIR;
    extern std::filesystem::path BIN_DIR;
    extern std::filesystem::path TMP_PATH;
    extern std::filesystem::path INPUT_DIR;
    extern std::filesystem::path OUTPUT_DIR;
    extern bool operating_system;
    extern std::filesystem::path MP4EDIT_BINARY;
    extern std::filesystem::path ZIP_BINARY;
    extern std::filesystem::path UNZIP_BINARY;

    void init(char* argv);
}