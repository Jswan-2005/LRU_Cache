#include <iostream>
#include <memory>
template <typename T>
class LRU_Cache {
public:
    LRU_Cache(int sz);
    ~LRU_Cache();
    void get(T c);
    void print_cache() const;
private:
    T* cache;
    int size;
};

template <typename T>
LRU_Cache<T>::LRU_Cache(int sz) {
    size = sz;
    for (int i = 0; i < size; i++) {
        cache[i] = T();
    }
}

template <typename T>
LRU_Cache<T>::~LRU_Cache() {
    delete[] cache;
}

template <typename T>
void LRU_Cache<T>::get(T c) {
    if (cache[0] == '\0') {
        std::cout << "Cache Miss for " << c << std::endl;
        cache[0] = c;
        return;
    }


    std::unique_ptr temp = std::make_unique<T[]>(size);
    for (int i = 0; i < size; ++i) {
        temp[i] = cache[i];
    }

    cache[0] = c;
    for (int i = 1; i < size; ++i) {
        if (cache[i] == c) {
            std::cout << "Cache Hit! for " << c << std::endl;
        }
        cache[i] = temp[i-1];
    }
    std::cout << "Cache Miss!" << std::endl;
}

template <typename T>
void LRU_Cache<T>::print_cache() const {
    for (int i = 0; i < size; i++) {
        std::cout << cache[i] << " ";
    }
    std::cout << std::endl;
}