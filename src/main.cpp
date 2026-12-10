#include "buffer_allocator.h"
#include "custom_forward_list.h"

#include <iostream>
#include <map>
#include <vector>

int factorial(int value) {
    int result = 1;
    for (int i = 2; i <= value; ++i) {
        result *= i;
    }
    return result;
}

int main(int, char**) {
    constexpr std::size_t n = 10;

    // 1. Создание std::map<int, int> со стандартным аллокатором
    {
        std::map<int, int> m;
        for (std::size_t i = 0; i < n; ++i) {
            m[i] = factorial(i);
        }
    }

    // 2. Создание std::map<int, int> с кастомным аллокатором
    {
        std::map<int, int, std::less<int>, BufferAllocator<std::pair<const int, int>, n>> m;
        for (std::size_t i = 0; i < n; ++i) {
            m[i] = factorial(i);
        }

        for (const auto &[key, value] : m) {
            std::cout << key << " " << value << "\n";
        }
    }

    // 3. Создание своего контейнера CustomForwardList<int> со стандартным аллокатором
    {
        CustomForwardList<int> sc;
        for (std::size_t i = 0; i < n; ++i) {
            sc.push_back(i);
        }
    }

    // 4. Создание своего контейнера CustomForwardList<int> с кастомным аллокатором
    {
        CustomForwardList<int, BufferAllocator<int, n>> sc;
        for (std::size_t i = 0; i < n; ++i) {
            sc.push_back(i);
        }

        for (const auto &elem : sc) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;
    }
}
