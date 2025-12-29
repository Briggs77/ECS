#pragma once

#include <iostream>
#include <cstddef>

#include "ECSManager.hpp"
#include "TestComponent.hpp"
#include "Result.hpp"

// Small POD result payload for AddComponentCommand
struct AddComponentResult {
    bool success;
};

// A command that adds a TestComponent to an entity and
// optionally sends a confirmation Result to a target node.
struct AddComponentCommand {
    const char* entityId;              // which entity to add to
    const char* componentId;           // component id/name
    int value;                         // value for TestComponent

    const char* confirmationResultId;  // Result.id to use
    std::size_t targetNodeIndex;       // which node to send confirmation to

    AddComponentCommand(const char* ent,
                        const char* comp,
                        int v,
                        const char* resultId,
                        std::size_t nodeIndex)
        : entityId(ent),
          componentId(comp),
          value(v),
          confirmationResultId(resultId),
          targetNodeIndex(nodeIndex)
    {}

    void execute(ECSManager& ecs) {
        std::cout << "[Command] Adding component "
                  << componentId << " to " << entityId << "\n";

        auto* comp = ecs.addComponent<TestComponent>(
            entityId,
            componentId,
            value
        );

        bool success = (comp != nullptr);

        // Build confirmation payload
        AddComponentResult payload{ success };

        // Wrap in a Result with the provided ID
        Result res(confirmationResultId, payload);

        // Send confirmation to the requested node
        ecs.sendResultToNode(targetNodeIndex, res);

        if (!success) {
            std::cout << "[Command] Failed to add component\n";
        }
    }
};
