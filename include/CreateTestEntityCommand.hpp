#pragma once

#include <iostream>
#include "ECSManager.hpp"
#include "TestComponent.hpp"

// A simple command that creates one entity and two TestComponents.
struct CreateTestEntityCommand {
    // IDs as const char* to keep the command trivially copyable
    const char* entityId;
    int valueA;
    int valueB;

    // Defaults match Test 1 behavior
    CreateTestEntityCommand(const char* entityId_ = "Entity_001",
                            int valueA_ = 42,
                            int valueB_ = 44)
        : entityId(entityId_), valueA(valueA_), valueB(valueB_) {}

    void execute(ECSManager& ecs) {
        std::cout << "[Command] CreateTestEntityCommand starting...\n";

        // 1. Create entity
        auto& e = ecs.createEntity(entityId);

        // 2. Add components with the configured values
        auto* compA = ecs.addComponent<TestComponent>(
            e.id,
            "TestComponent_A",
            valueA
        );

        auto* compB = ecs.addComponent<TestComponent>(
            e.id,
            "TestComponent_B",
            valueB
        );

        if (compA && compB) {
            std::cout << "[Command] Components added successfully.\n";
        } else {
            std::cout << "[Command] FAILED to add components.\n";
        }
    }
};
