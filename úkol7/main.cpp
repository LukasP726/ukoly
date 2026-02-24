#include <vector>
#include <array>
#include <list>
#include <iostream>
#include <algorithm>


// rekurzivní metoda
// T - hledaná hodnota, Container - první kontejner, Containers - ostatní
namespace recursive_version {
    template <typename T, typename Container, typename... Containers>
    bool Any_Of_Contains(const T& value, const Container& c, const Containers&... containers) {

        bool found_in_first = std::find(c.begin(), c.end(), value) != c.end();

        if constexpr (sizeof...(containers) == 0)
            return found_in_first; // žádné další kontejnery
        else
            return found_in_first || Any_Of_Contains(value, containers...); // rekurze přes zbytek
    }
}

// a nebo elegantnější varianta pomocí fold expression(c++17+)
// T - hledaná hodnota, Containers - všechny
namespace fold_version {
    template <typename T, typename... Containers>
    bool Any_Of_Contains(const T& value, const Containers&... containers) {
        return ((std::find(containers.begin(), containers.end(), value) != containers.end()) || ...);
    }
}


template <typename... Args>
void Quoted_Print(const Args&... args) {
    ((std::cout << "\"" << args << "\" "), ...);
    std::cout << std::endl;
}

int main() {
    std::vector<int> v1 = {1, 2, 3, 4};
    std::array<int, 5> v2 = {10, 20, 30, 40, 50};
    std::list<int> v3 = {100, 200, 300};

    std::cout << std::boolalpha;
    std::cout << "Test rekurzivni Any_Of_Contains:\n";
    std::cout << "3 : " << recursive_version::Any_Of_Contains(3, v1, v2, v3) << "\n";
    std::cout << "25 : " << recursive_version::Any_Of_Contains(25, v1, v2, v3) << "\n\n";


    std::cout << std::boolalpha;
    std::cout << "Test fold Any_Of_Contains:\n";
    std::cout << "3 : " << fold_version::Any_Of_Contains(3, v1, v2, v3) << "\n";
    std::cout << "25 : " << fold_version::Any_Of_Contains(25, v1, v2, v3) << "\n\n";

    std::cout << "Test Quoted_Print:\n";
    Quoted_Print("abraca", 68, 313, 2.529, "dabra", 'c');
}
