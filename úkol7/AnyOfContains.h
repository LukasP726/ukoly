#pragma once
#include <algorithm>




// rekurzivní metoda
// T - hledaná hodnota, Container - první kontejner, Containers - ostatní
namespace recursive_version {
    template <typename T, typename Container, typename... Containers>
    bool Any_Of_Contains(const T& value, const Container& c, const Containers&... containers) {
        // std::find vrací iterator, pokud najde prvek, jinak end()
        bool found_in_first = std::find(c.begin(), c.end(), value) != c.end();

        if constexpr (sizeof...(containers) == 0)
            return found_in_first; // žádné další kontejnery
        else
            return found_in_first || Any_Of_Contains(value, containers...); // rekurze přes zbytek
    }
}

// a nebo můžeme udělat elegantnější variantu pomocí fold expression(c++17+)
// T - hledaná hodnota, Containers - všechny
namespace fold_version {
    template <typename T, typename... Containers>
    bool Any_Of_Contains(const T& value, const Containers&... containers) {
        return ((std::find(containers.begin(), containers.end(), value) != containers.end()) || ...);
    }
}


