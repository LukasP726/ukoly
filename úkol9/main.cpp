import filesystem_utils;  // import C++20 modulu

#include <iostream>
#include <string>

int main() {
    std::string dir = ".";  // aktuální adresář

    // 1) Najdeme všechny soubory s příponou .txt
    auto txt_files = Find_Files_With_Extension(dir, ".txt");
    std::cout << "TXT files found:\n";
    for (const auto& f : txt_files)
        std::cout << "  " << f << "\n";

    // 2) Najdeme soubory, jejichž název obsahuje "test" (regex)
    auto matched_files = Find_Files_Containing(dir, ".*test.*");
    std::cout << "\nFiles matching regex '.*test.*':\n";
    for (const auto& f : matched_files)
        std::cout << "  " << f << "\n";

    return 0;
}
