#pragma once

#include <string>
#include <typeinfo>
#include <type_traits>
#include <cstddef>
#include <cstring>
#include <new>

struct Result {
    static constexpr size_t StorageSize  = 64;
    static constexpr size_t StorageAlign = alignof(std::max_align_t);

    std::string id;                      // result key
    const std::type_info* typeInfo = nullptr;

    alignas(StorageAlign) unsigned char storage[StorageSize]{};

    Result() = default;

    template<typename T>
    Result(const std::string& id_, const T& value)
        : id(id_), typeInfo(&typeid(T))
    {
        static_assert(sizeof(T) <= StorageSize,
                      "Result too large for inline buffer");
        static_assert(std::is_trivially_copyable_v<T>,
                      "Result T must be trivially copyable");

        std::memcpy(storage, &value, sizeof(T));
    }

    template<typename T>
    T* get() {
        if (!typeInfo || *typeInfo != typeid(T))
            return nullptr;
        return reinterpret_cast<T*>(storage);
    }
};
