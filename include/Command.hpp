#pragma once
#include "ECSManager.hpp"

class Command {
public:
    using ExecFn = void(*)(void*, ECSManager&);

    static constexpr size_t StorageSize  = 64;
    static constexpr size_t StorageAlign = alignof(std::max_align_t);

private:
    alignas(StorageAlign) unsigned char storage[StorageSize];
    ExecFn execFn = nullptr;

public:
    Command() = default;

    template<typename T>
    Command(const T& cmd) {
        static_assert(sizeof(T) <= StorageSize,
            "Command too large for inline storage");
        new (storage) T(cmd);
        execFn = [](void* p, ECSManager& ecs) {
            static_cast<T*>(p)->execute(ecs);
        };
    }

    void execute(ECSManager& ecs) {
        execFn(storage, ecs);
    }
};
