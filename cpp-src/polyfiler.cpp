#include "polyfiler.hpp"

Polyfiler::Polyfiler() {
    srand(time(nullptr));
}

Polyfiler::~Polyfiler() { }

std::string Polyfiler::padLeft(std::string string, int targetLen, char padChar) {
    std::ostringstream oss;
    while (oss.str().length() != targetLen - string.length()) {
        oss << padChar;
    }
    oss << string;
    return oss.str();
}

// Get random hex-string of determine length
std::string Polyfiler::getRandomHex(int length) {
    std::stringstream ss;
    char hex_characters[]={'0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'};
    for (int i = 0; i < length; ++i) {
        ss << hex_characters[rand() % 16];
    }
    return ss.str();
}

// Transorm 32-bit integer into 4-bytes vector big endian
std::vector<uint8_t> Polyfiler::toBigEndian(uint32_t value) {
    std::vector<uint8_t> number(4);
    number[0] = (value >> 24) & 0xFF;
    number[1] = (value >> 16) & 0xFF;
    number[2] = (value >> 8) & 0xFF;
    number[3] = value & 0xFF;
    return number;
}

// Transorm 32-bit integer into 4-bytes vector little endian
std::vector<uint8_t> Polyfiler::toLittleEndian(uint32_t value) {
    std::vector<uint8_t> number(4);
    number[3] = (value >> 24) & 0xFF;
    number[2] = (value >> 16) & 0xFF;
    number[1] = (value >> 8) & 0xFF;
    number[0] = value & 0xFF;
    return number;
}

// Initialze temporary namings for each run
void Polyfiler::initTmps() {

    // m_tmp = getRandomHex(10);
    m_tmp = "aboba123";
    m_outputFile = settings::OUTPUT_DIR / ("polyfile" + getRandomHex(8));
    m_pngFile = settings::TMP_PATH / (m_tmp + ".png");
    m_atomFile = settings::TMP_PATH / ( m_tmp + ".atom");

    m_ftypBuffer.resize(256 + 32, 0);

    m_oneMp4File = settings::TMP_PATH / ( m_tmp + "1.mp4");
    m_twoMp4File = settings::TMP_PATH / ( m_tmp + "2.mp4");
}

// Cut off extra metadata and translate image to png file using STB files (from github)
void Polyfiler::normalizeImage() {
    int width, height, channels;
    unsigned char* img = stbi_load(m_inputImage.string().c_str(), &width, &height, &channels, 4);
    if (!img) {
        std::runtime_error("Failed to load image");
    }

    int success = stbi_write_png(m_pngFile.string().c_str(), width, height, 4, img, width * 4);
    stbi_image_free(img);

    if (!success) {
        std::runtime_error("Failed to save png");
    }
}

// Get very first version of FTYP header section for first atom-file
void Polyfiler::prepareFtypBuffer() {
    m_ftypBuffer[2] = 1;
    std::memcpy(m_ftypBuffer.data() + 4, "ftyp", 4);
    m_ftypBuffer[3] = 32;
    std::vector<uint8_t> defaultHeader = {
            0x00, 0x00, 0x00, 0x20, 0x66, 0x74, 0x79, 0x70,
            0x69, 0x73, 0x6f, 0x6d, 0x00, 0x00, 0x02, 0x00,
            0x69, 0x73, 0x6f, 0x6d, 0x69, 0x73, 0x6f, 0x32,
            0x61, 0x76, 0x63, 0x31, 0x6d, 0x70, 0x34, 0x31,
    };
    for (size_t i = 0; i < 32; ++i) {
        m_ftypBuffer[256 + i] = defaultHeader[i];
    }

    m_ftypBuffer[12] = 32;
    int filesize = std::filesystem::file_size(m_pngFile);
    std::memcpy(m_ftypBuffer.data() + 14, toLittleEndian(filesize).data(), 4);
}

// Defines offset for png data start position. Need for MP4 skip-section
int Polyfiler::definePngOffset(const std::vector<uint8_t>& skipBufferHead, const std::string& htmlString) {
    std::ifstream fin(m_twoMp4File, std::ios::binary);
    
    if (!fin) {
        std::cerr << "Failed to open file: " << m_twoMp4File << std::endl;
        return -1;
    }
    
    const size_t bufferSize = 8192;
    const size_t patternSize = skipBufferHead.size();
    size_t keepSize = patternSize - 1;
    
    // Processing buffer
    std::vector<uint8_t> buffer;
    size_t filePosition = 0;
    
    while (fin) {
        
        // Read another chunk
        std::vector<uint8_t> chunk(bufferSize);
        fin.read(reinterpret_cast<char*>(chunk.data()), bufferSize);
        size_t bytesRead = fin.gcount();
        
        if (bytesRead == 0) break;
        
        // Fill buffer
        buffer.insert(buffer.end(), chunk.begin(), chunk.begin() + bytesRead);
        
        // Если в буфере достаточно данных для поиска
        if (buffer.size() >= patternSize) {
            // Ищем паттерн во всем буфере
            auto it = std::search(
                buffer.begin(), buffer.end(),
                skipBufferHead.begin(), skipBufferHead.end()
            );
            
            // If pattern found
            if (it != buffer.end()) {
                
                size_t positionInBuffer = std::distance(buffer.begin(), it);
                
                size_t foundPosition = filePosition + positionInBuffer;
                
                fin.close();
                return static_cast<int>(foundPosition + 8 + htmlString.size());
            }
            

            // If no pattern found, leave patternSize - 1 bytes cause start of pattern can cross
            // boundary of chunks
            if (buffer.size() > keepSize) {
                // Shift for checked bytes subtract boundary
                filePosition += (buffer.size() - keepSize);
                
                // leave only last keepSize bytes
                std::vector<uint8_t> newBuffer(
                    buffer.end() - keepSize,
                    buffer.end()
                );
                buffer.swap(newBuffer);
            }
            // If buffer.size() <= keepSize do nothing
        }
    }
    
    // Check the rest of the buffer
    if (buffer.size() >= patternSize) {
        auto it = std::search(
            buffer.begin(), buffer.end(),
            skipBufferHead.begin(), skipBufferHead.end()
        );
        
        if (it != buffer.end()) {
            size_t positionInBuffer = std::distance(buffer.begin(), it);
            size_t foundPosition = filePosition + positionInBuffer;
            
            fin.close();
            return static_cast<int>(foundPosition + 8 + htmlString.size());
        }
    }
    
    fin.close();
    return -1;
}

// Interacts with MP4 files via mp4edit binary
void Polyfiler::operateAtom(const char* operation, const char* param, std::filesystem::path& inputFile, std::filesystem::path& outputFile, const std::vector<uint8_t>& buffer) {
    std::ofstream fout(m_atomFile, std::ios::binary);
    fout.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    fout.close();
    std::string pipeline = std::format("\"{}\" --{} {}:\"{}\" \"{}\" \"{}\"", settings::MP4EDIT_BINARY.string(), operation, param, m_atomFile.string(), inputFile.string(), outputFile.string());
    system(pipeline.c_str());
}

std::string Polyfiler::buildHtmlPayload() {

    std::ifstream fin(m_inputHtml);

    std::ostringstream ss;
    ss << fin.rdbuf();

    std::string htmlContent = ss.str();
    fin.close();
    return "--><style>body{font-size:0}</style><div style=font-size:initial>" + htmlContent + "</div><!--";
}

std::map<std::string, std::vector<uint8_t>> Polyfiler::evaluateSkip(std::string& htmlString) {
    std::map<std::string, std::vector<uint8_t>> result;

    size_t pngSize = std::filesystem::file_size(m_pngFile);
    std::vector<uint8_t> skipBufferData(pngSize + htmlString.size(), 0);

    std::memcpy(skipBufferData.data(), htmlString.c_str(), htmlString.size());

    std::ifstream fin(m_pngFile, std::ios::binary);
    fin.read(reinterpret_cast<char*>(skipBufferData.data() + htmlString.size()), pngSize);

    std::vector<uint8_t> skipBufferHead(8);

    uint32_t skipSize = static_cast<uint32_t>(skipBufferData.size() + 8);
    auto beSkipSize = toBigEndian(skipSize);
    std::memcpy(skipBufferHead.data(), beSkipSize.data(), 4);
    std::memcpy(skipBufferHead.data() + 4, "skip", 4);

    std::vector<uint8_t> skipBuffer(skipSize, 0);
    std::memcpy(skipBuffer.data(), skipBufferHead.data(), 8);
    std::memcpy(skipBuffer.data() + 8, skipBufferData.data(), skipBufferData.size());

    result["skipHead"] = std::move(skipBufferHead);
    result["skipData"] = std::move(skipBufferData);
    result["skipBuffer"] = std::move(skipBuffer);
    return result;
}

int Polyfiler::finishFtyp(int pngOffset) {
    int atomFreeAddress = 22;
    
    std::memcpy(m_ftypBuffer.data() + 18, toLittleEndian(pngOffset).data(), 4);
    m_ftypBuffer[4] = 0x01;
    m_ftypBuffer[5] = 0x00;
    m_ftypBuffer[6] = 0x00;
    m_ftypBuffer[7] = 0x00;
    std::memcpy(m_ftypBuffer.data() + 240, "isomiso2avc1mp41", 16);

    std::memcpy(m_ftypBuffer.data() + atomFreeAddress, m_extra.c_str(), m_extra.size());
    atomFreeAddress += m_extra.size();

    std::memcpy(m_ftypBuffer.data() + atomFreeAddress, "<!--", 4);
    atomFreeAddress += 4;
    return atomFreeAddress;
}

void Polyfiler::pdfFirstStep(int atomFreeAddress) {

    std::vector<uint8_t> pdfBuffer(9);
    const size_t mp4Size = std::filesystem::file_size(m_twoMp4File);
    m_ftypBuffer[atomFreeAddress] = 0x0A;

    std::ifstream fin(m_inputPdf, std::ios::binary);
    if (!fin) {
        std::cerr << "Cannot read " << m_inputPdf << "\n";
        return;
    }
    fin.read(reinterpret_cast<char*>(pdfBuffer.data()), 9);
    fin.close();
    std::memcpy(m_ftypBuffer.data() + atomFreeAddress + 1, pdfBuffer.data(), 9);
    atomFreeAddress += 10;

    std::string objString;
    size_t offset = 30 + std::to_string(mp4Size).length();
    do {
        offset--;
        objString = std::format("\n1 0 obj\n<</Length {}>>\nstream\n", mp4Size - atomFreeAddress - m_extra.length() - offset);
    } while (offset != objString.length());

    std::memcpy(m_ftypBuffer.data() + atomFreeAddress + m_extra.length(), objString.c_str(), objString.length());
    atomFreeAddress += objString.length();
}

void Polyfiler::pdfSecondStep() {
    const std::string objectTerminator = "\nendstream\nendobj\n";
    const size_t pdfSize = std::filesystem::file_size(m_inputPdf);
    std::vector<uint8_t> pdfBuffer(pdfSize + objectTerminator.size() + 10);
    std::memcpy(pdfBuffer.data(), objectTerminator.c_str(), objectTerminator.size());
    std::ifstream fin(m_inputPdf, std::ios::binary);
    if (!fin) {
        std::cerr << "Cannot open " << m_inputPdf << "\n";
        return;
    }
    fin.read(reinterpret_cast<char*>(pdfBuffer.data() + objectTerminator.size()), pdfSize);
    fin.close();

    // patterns for search
    const std::vector<uint8_t> xrefPattern = {'\n','x','r','e','f'};
    const std::vector<uint8_t> offsetPattern = {'\n','0','0','0','0','0','0','0','0','0','0'};
    const std::vector<uint8_t> startxrefPattern = {'\n','s','t','a','r','t','x','r','e','f'};

    // Find cross-reference table
    const auto xrefStartIt = std::search(pdfBuffer.begin(), pdfBuffer.end(),
                                        xrefPattern.begin(), xrefPattern.end());
    const size_t xrefStart = std::distance(pdfBuffer.begin(), xrefStartIt) + 1;

    const auto offsetStartIt = std::search(pdfBuffer.begin() + xrefStart, pdfBuffer.end(),
                                            offsetPattern.begin(), offsetPattern.end());
    const size_t offsetStart = std::distance(pdfBuffer.begin(), offsetStartIt) + 1;

    const auto startxrefStartIt = std::search(pdfBuffer.begin() + xrefStart, pdfBuffer.end(),
                                            startxrefPattern.begin(), startxrefPattern.end());
    const size_t startxrefStart = std::distance(pdfBuffer.begin(), startxrefStartIt) + 1;
    
    const auto startxrefEndIt = std::find(pdfBuffer.begin() + startxrefStart + 11, pdfBuffer.end(), 0x0A);
    const size_t startxrefEnd = std::distance(pdfBuffer.begin(), startxrefEndIt);

    if (xrefStartIt == pdfBuffer.end() ||
        offsetStartIt == pdfBuffer.end() ||
        startxrefStartIt == pdfBuffer.end() ||
        startxrefEndIt == pdfBuffer.end()) {
        std::cerr << "Failed to find xref table\n";
        return;
    }
    
    // Attempt to fix offsets
    try {
        std::string xrefHeader(
                reinterpret_cast<char*>(pdfBuffer.data() + xrefStart),
                offsetStart - xrefStart);
        
        std::istringstream iss(xrefHeader);
        std::string token, last;
        while (iss >> token) {
            last = token;
        }
        size_t count = std::stoi(last);
        size_t curr = offsetStart;
        for (size_t i = 0; i < count; ++i) {
            std::string part (
                reinterpret_cast<char*>(pdfBuffer.data() + curr),
                10
            );
            std::istringstream iss(part);
            iss >> token;
            const size_t offset = std::stoi(token);
            const size_t newOffset = offset + std::filesystem::file_size(m_outputFile) + objectTerminator.size();
            const auto slice = padLeft(std::to_string(newOffset), 10);
            std::memcpy(pdfBuffer.data() + curr, slice.c_str(), 10);
            auto currIt = std::find(pdfBuffer.begin() + curr + 1, pdfBuffer.end(), 0x0A);
            curr = std::distance(pdfBuffer.begin(), currIt) + 1;
        }
        // Adjust startxref offset
        std::ostringstream oss;
        auto firstIt = pdfBuffer.begin() + startxrefStart + 10;
        auto lastIt = pdfBuffer.begin() + startxrefEnd;
        std::vector<uint8_t> slice = std::vector<uint8_t>(firstIt, lastIt);
        for (auto x : slice) {
            oss << x;
        }
        const int startxref = std::stoul(oss.str());
        const size_t outputSize = std::filesystem::file_size(m_outputFile);
        const std::string newStartxref = std::to_string(startxref + outputSize + objectTerminator.size());
        std::memcpy(pdfBuffer.data() + startxrefStart + 10, newStartxref.c_str(), newStartxref.size());
        // Previous operations could break EOF section so lets fix it just in case
        size_t eofPos = startxrefStart + 10 + newStartxref.size();
        std::string eofStr = "\n%%EOF\n";
        std::memcpy(pdfBuffer.data() + eofPos, eofStr.c_str(), eofStr.length());
        for (size_t i = startxrefStart + newStartxref.size() + 17; i < pdfBuffer.size(); i++) {
            pdfBuffer[i] = 0;
        }
    } catch (...) {
        std::cerr << "Warning: Failed to fix PDF offset. This is probably OK" << "\n";
    }

    std::ofstream fout(m_outputFile, std::ios::binary | std::ios::app);
    fout.write(reinterpret_cast<char*>(pdfBuffer.data()), pdfBuffer.size());
    fout.close();
}

void Polyfiler::fixOutputFile() {
    std::ofstream fout(m_outputFile, std::ios::binary | std::ios::in | std::ios::out);
    fout.seekp(3);
    fout.write("\x00", 1);
    fout.close();
}

void Polyfiler::insertZipLike() {
    auto tmpArchiveDir = settings::TMP_PATH / (m_tmp + "dir");
    std::filesystem::create_directory(tmpArchiveDir);
    std::string pipeline = std::format("\"{}\" -d \"{}\" \"{}\"", settings::UNZIP_BINARY.string(), tmpArchiveDir.string(), m_inputZipLike.string());
    std::cout << pipeline << "\n";
    system(pipeline.c_str());

    pipeline = std::format("cd \"{}\" && \"{}\" -r9 \"../{}.zip\" .", tmpArchiveDir.string(), settings::ZIP_BINARY.string(), m_tmp);
    system(pipeline.c_str());

    std::ifstream fin(settings::TMP_PATH / (m_tmp + ".zip"), std::ios::binary | std::ios::in);
    std::ofstream fout(m_outputFile, std::ios::binary | std::ios::app);

    if (!fin.is_open()) {
        std::cerr << "File not found";
        return;
    }
    fout << fin.rdbuf();

    fin.close();
    fout.close();

    pipeline = std::format("\"{}\" -A \"{}\"", settings::ZIP_BINARY.string(), m_outputFile.string());
    std::cout << pipeline << "\n";
    system(pipeline.c_str());

    std::filesystem::remove_all(tmpArchiveDir);
    std::filesystem::remove_all(settings::TMP_PATH / (m_tmp + ".zip"));
}

void Polyfiler::setInputImage(const std::string& imagePath) {
    m_inputImage = std::filesystem::canonical(
        std::filesystem::absolute(std::filesystem::path(imagePath))
    );
}

void Polyfiler::setInputVideo(const std::string& videoPath) {
    m_inputVideo = std::filesystem::canonical(
        std::filesystem::absolute(std::filesystem::path(videoPath))
    );
}

void Polyfiler::setInputHtml(const std::string& htmlPath) {
    m_inputHtml = std::filesystem::canonical(
        std::filesystem::absolute(std::filesystem::path(htmlPath))
    );
}

void Polyfiler::setInputPdf(const std::string& pdfPath) {
    m_inputPdf = std::filesystem::canonical(
        std::filesystem::absolute(std::filesystem::path(pdfPath))
    );
}

void Polyfiler::setInputZipLike(const std::string& zipLikePath) {
    m_inputZipLike = std::filesystem::canonical(
        std::filesystem::absolute(std::filesystem::path(zipLikePath))
    );
}

void Polyfiler::cleanup(bool full) {
    try {
        for (const auto& entry : std::filesystem::directory_iterator(settings::TMP_PATH)) {
            if (entry == m_pngFile || entry == m_oneMp4File || entry == m_twoMp4File ||
                entry  == m_atomFile) {
                std::filesystem::remove(entry);
                }
        }
    } catch (std::filesystem::filesystem_error &ex) {
        std::cerr << ex.what() << '\n';
    }
    if (full) {
        for (const auto& entry : std::filesystem::directory_iterator(settings::OUTPUT_DIR)) {
            if (entry.path().string().find("README.md") == std::string::npos) {
                    std::filesystem::remove(entry);
                }
        }
    }
}

void Polyfiler::merge(bool full) {
    initTmps();
    normalizeImage();
    prepareFtypBuffer();
    operateAtom("replace", "ftyp", m_inputVideo, m_oneMp4File, m_ftypBuffer);
    std::string htmlString = buildHtmlPayload();
    auto skip = evaluateSkip(htmlString);
    operateAtom("insert", "skip", m_oneMp4File, m_twoMp4File, skip["skipBuffer"]);
    int offset = definePngOffset(skip["skipHead"], htmlString);
    int atomFreeAddress = finishFtyp(offset);
    if (m_inputPdf != settings::INPUT_DIR / "empty.pdf") {
        pdfFirstStep(atomFreeAddress);
    }
    operateAtom("replace", "ftyp", m_twoMp4File, m_outputFile, m_ftypBuffer);

    fixOutputFile();
    if (m_inputPdf != settings::INPUT_DIR / "empty.pdf") {
        try {
            pdfSecondStep();
        } catch (...) {
            std::cerr << "Cannot merge pdf" << "n";
        }
    }

    if (m_inputZipLike != settings::INPUT_DIR / "empty.zip") {
        insertZipLike();
    }

    cleanup();
}