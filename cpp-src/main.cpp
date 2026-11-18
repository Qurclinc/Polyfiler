#include <iostream>
#include "polyfiler.hpp"

int main(int argc, char** argv) {
    settings::init(argv[0]);
    auto polyfiler = Polyfiler();

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--image" && i + 1 < argc) {
            std::string imagePath = argv[++i];
            polyfiler.setInputImage(imagePath);
        }

        else if (arg == "--video" && i + 1 < argc) {
            std::string videoPath = argv[++i];
            polyfiler.setInputVideo(videoPath);
        }
        
        else if (arg == "--html" && i + 1 < argc) {
            std::string htmlPath = argv[++i];
            polyfiler.setInputHtml(htmlPath);
        }

        else if (arg == "--pdf" && i + 1 < argc) {
            std::string pdfPath = argv[++i];
            polyfiler.setInputPdf(pdfPath);
        }

        else if (arg == "--zip" && i + 1 < argc) {
            std::string zipLikePath = argv[++i];
            polyfiler.setInputZipLike(zipLikePath);
        }

        else if (arg == "--clean") {
            polyfiler.cleanup(true);
        }
    }
    
    polyfiler.merge();
    return 0;
}