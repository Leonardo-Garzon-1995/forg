#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: forg <target_folder>\n";
        return 1;
    }

    fs::path targetFolder = argv[1] == "." ? fs::current_path() : argv[1];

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

}