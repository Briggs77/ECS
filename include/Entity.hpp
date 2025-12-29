#pragma once
#include <string>
#include <unordered_map>

struct Component;

struct Entity {
    using Id = std::string;

    Id id; // also serves as the "name" of the entity

    // componentId (string) → Component*
    std::unordered_map<std::string, Component*> components;
};
