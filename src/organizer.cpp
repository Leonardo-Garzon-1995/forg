#include "organizer.h"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem; 

int organizeFolder(std::string path) {
    fs::path targetFolder { path == "." ? fs::current_path() : path };

    if (!fs::exists(targetFolder)) {
        std::cerr << "Folder does not exist.\n";
        return 1;
    }

    for (const auto& entry : fs::directory_iterator(targetFolder)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        std::string extension { entry.path().extension().string() };

        std::string category {};

        if (extension == ".jpg" || extension == ".png") {
            category = "images";
        } else if (extension == ".pdf" || extension == ".txt" || extension == ".docx") {
            category = "documents";
        } else if (extension == ".mp4") {
            category = "videos";
        } else if (extension == ".mp3") {
            category = "music";
        } else {
            category = "others";
        }

        fs::path destinationDir = targetFolder / category;

        if (!fs::exists(destinationDir)) {
            fs::create_directory(destinationDir);
        }

        fs::path destinationPath = destinationDir / entry.path().filename();
        fs::rename(entry.path(), destinationPath);

        std::cout << "Moved: "
                  << entry.path().filename()
                  << " -> "
                  << category
                  << '\n';
    }

    return 0;
}