#pragma once
#include <iostream>

template <typename... Args>
void Quoted_Print(const Args&... args) {
    ((std::cout << "\"" << args << "\" "), ...);
    std::cout << std::endl;
}
