#pragma once
#include <algorithm>
#include <string.h>
#include <format>
#include <filesystem>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <fstream>
#include <vector>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <map>

#include "settings.hpp"
#include "stb_image.h"
#include "stb_image_write.h"

class Polyfiler {

// Fields
private:
    std::string m_extra = "";
    std::filesystem::path m_inputVideo = settings::INPUT_DIR / "empty.mp4";
    std::filesystem::path m_inputImage = settings::INPUT_DIR / "empty.png";
    std::filesystem::path m_inputHtml = settings::INPUT_DIR / "empty.html";
    std::filesystem::path m_inputPdf = settings::INPUT_DIR / "empty.pdf";
    std::filesystem::path m_inputZipLike = settings::INPUT_DIR / "empty.zip";

    std::string m_tmp;
    std::filesystem::path m_outputFile;
    std::filesystem::path m_pngFile;
    std::filesystem::path m_atomFile;

    std::vector<uint8_t> m_ftypBuffer;
    std::filesystem::path m_oneMp4File;
    std::filesystem::path m_twoMp4File;

// Methods
private:
    std::string padLeft(std::string string, int targetLen, char padChar='0');
    std::string getRandomHex(int length);
    std::vector<uint8_t> toBigEndian(uint32_t value);
    std::vector<uint8_t> toLittleEndian(uint32_t value);
    void initTmps();
    void normalizeImage();
    void prepareFtypBuffer();
    void operateAtom(
        const char* operation, const char* param, std::filesystem::path& inputFile, std::filesystem::path& outputFile, const std::vector<uint8_t>& buffer
    );
    std::string buildHtmlPayload();
    std::map<std::string, std::vector<uint8_t>> evaluateSkip(std::string& htmlString);
    int definePngOffset(const std::vector<uint8_t>& skipBufferHead, const std::string& htmlString);
    int finishFtyp(int pngOffset);
    void pdfFirstStep(int atomFreeAddress);
    void pdfSecondStep();
    void fixOutputFile();
    void insertZipLike();

    
    public:
    Polyfiler();
    ~Polyfiler();
    
    void merge(bool full=false);
    void cleanup(bool full=false);
    
    void setInputImage(const std::string& imagePath);
    void setInputVideo(const std::string& videoPath);
    void setInputHtml(const std::string& htmlPath);
    void setInputPdf(const std::string& pdfPath);
    void setInputZipLike(const std::string& zipPath);
    const std::filesystem::path& getInputImage() { return m_inputImage; }
    const std::filesystem::path& getInputVideo() { return m_inputVideo; }
    const std::filesystem::path& getInputHtml() { return m_inputHtml; }
    const std::filesystem::path& getInputPdf() { return m_inputPdf; }
    const std::filesystem::path& getInputZipLike() { return m_inputZipLike; }
};