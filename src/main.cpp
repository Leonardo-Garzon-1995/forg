#include "organizer.h"
#include <iostream>
#include <filesystem>


namespace fs = std::filesystem;

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cerr << "Usage: forg <target_folder>\n";
        return 1;
    }

    organizeFolder(argv[1]);



}