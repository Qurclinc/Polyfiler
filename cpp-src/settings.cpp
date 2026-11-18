#include "settings.hpp"

namespace settings {
    std::filesystem::path BASE_DIR;
    std::filesystem::path BIN_DIR;
    std::filesystem::path TMP_PATH;
    std::filesystem::path INPUT_DIR;
    std::filesystem::path OUTPUT_DIR;
    bool operating_system = OS;
    std::filesystem::path MP4EDIT_BINARY;
    std::filesystem::path ZIP_BINARY;
    std::filesystem::path UNZIP_BINARY;

    void init(char* argv0) {
        auto exe = std::filesystem::canonical(argv0);
        auto root = exe.parent_path().parent_path();

        BASE_DIR = root / "files";
        BIN_DIR = root / "bin";
        
        TMP_PATH = BASE_DIR / "tmp";
        INPUT_DIR = BASE_DIR / "input";
        OUTPUT_DIR = BASE_DIR / "output";
        MP4EDIT_BINARY = BIN_DIR / (operating_system ? "mp4edit" : "mp4edit.exe");
        ZIP_BINARY = BIN_DIR / (operating_system ? "zip" : "unzip.exe");
        UNZIP_BINARY = BIN_DIR / (operating_system ? "unzip" : "unzip.exe");
    }
    // void init() {
    //     BASE_DIR = std::filesystem::canonical(
    //         std::filesystem::absolute(std::filesystem::path("../files"))
    //     );
    //     TMP_PATH = BASE_DIR / "tmp";
    //     INPUT_DIR = BASE_DIR / "input";
    //     OUTPUT_DIR = BASE_DIR / "output";
    //     MP4EDIT_BINARY = std::filesystem::canonical(
    //         std::filesystem::absolute(std::filesystem::path("../core") / "bin" / (operating_system ? "mp4edit" : "mp4edit.exe"))
    //     );
    //     ZIP_BINARY = std::filesystem::canonical(
    //         std::filesystem::absolute(std::filesystem::path("../core") / "bin" / (operating_system ? "zip" : "unzip.exe"))
    //     );
    //     UNZIP_BINARY = std::filesystem::canonical(
    //         std::filesystem::absolute(std::filesystem::path("../core") / "bin" / (operating_system ? "unzip" : "unzip.exe"))
    //     );
    // }
}