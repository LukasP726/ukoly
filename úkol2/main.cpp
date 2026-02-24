#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdio>
#include <stdexcept>



struct FileCloser {
    void operator()(FILE* f) const {
        if (f) fclose(f);
    }
};

using unique_file = std::unique_ptr<FILE, FileCloser>;

class RAII_File {
private:
    unique_file file;       // unikátní vlastnictví FILE*
    std::string filename;   // jméno souboru (používá se při hlášení chyb)
    std::string mode;       // mód otevření ("r", "w", ...)

public:
    // Konstruktor otevře soubor a při neúspěchu vyhodí výjimku
    RAII_File(const std::string& fname, const std::string& m)
        : file(fopen(fname.c_str(), m.c_str())), filename(fname), mode(m)
    {
        if (!file) {
            throw std::runtime_error("Nepodarilo se otevrit soubor: " + fname);
        }
    }

    // Načte jeden řádek ze souboru
    // – vrátí řetězec s obsahem řádku včetně znaku '\n'
    // – při EOF nebo chybě vrací prázdný string
    std::string Read_Line() {
        char buffer[1024];
        if (fgets(buffer, sizeof(buffer), file.get())) {
            return std::string(buffer);
        }
        return "";
    }

    // Zapíše jeden řádek do souboru
    // – přidá '\n' na konec
    // – při chybě zápisu vyhodí výjimku
    void Write_Line(const std::string& line) {
        if (fputs(line.c_str(), file.get()) == EOF || fputs("\n", file.get()) == EOF) {
            throw std::runtime_error("Chyba pri zapisu do souboru: " + filename);
        }
    }
};


// Funkce, která vytvoří několik souborů a zapíše do nich obsah
// – soubory se otevřou pro zápis ("w")
// – každý soubor dostane jiný text
// – zápis se provede pomocí RAII_File::Write_Line
void Generate_Files()
{
    std::vector<RAII_File> files;
    files.emplace_back("file1.txt", "w");
    files.emplace_back("file2.txt", "w");
    files.emplace_back("file3.txt", "w");

    std::vector<std::string> contents = {
        "prvni soubor",
        "druhy soubor",
        "treti soubor"
    };

    for (size_t i = 0; i < files.size(); ++i) {
        files[i].Write_Line(contents[i]);
    }
}

// Funkce, která ověří, zda soubory obsahují očekávaný text
// – soubory se otevřou pro čtení ("r")
// – načtou se řádky pomocí RAII_File::Read_Line
// – porovnají se s očekávaným obsahem
// – vrátí true, pokud obsah sedí; jinak false
bool Verify_Files()
{
    std::vector<RAII_File> files;
    files.emplace_back("file1.txt", "r");
    files.emplace_back("file2.txt", "r");
    files.emplace_back("file3.txt", "r");

    std::vector<std::string> expected = {
        "prvni soubor\n",
        "druhy soubor\n",
        "treti soubor\n"
    };

    for (size_t i = 0; i < files.size(); ++i) {
        std::string line = files[i].Read_Line();
        if (line != expected[i]) {
            return false;
        }
    }
    return true;
}

int main(int argc, char** argv)
{
    try {
        Generate_Files();

        const bool outcome = Verify_Files();

        if (outcome)
            std::cout << "Vse probehlo v poradku" << std::endl;
        else
            std::cerr << "Vyskytla se chyba!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Chyba: " << e.what() << std::endl;
    }

    return 0;
}