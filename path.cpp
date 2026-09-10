#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;


int main() {

    std::cout << fs::current_path();
}