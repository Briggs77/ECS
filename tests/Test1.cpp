#include <iostream>
#include "Test1.hpp"
#include "Node.hpp"
#include "ECSManager.hpp"
#include "TestComponent.hpp"

// ---------------------------------------------
// Test 1
// Create an entity and attach two TestComponents
// ---------------------------------------------
void test1() {
    std::cout << "[Test 1] Starting...\n";

    // Node array (lifetime is the duration of this test)
    Node nodes[1];

    // ECSManager now requires a self-node index (here, 0)
    ECSManager ecs(nodes, 0);

    // 1. Create entity with caller-defined ID
    auto& e = ecs.createEntity("Entity_001");

    // 2. Add two instances of the same component type
    auto* compA = ecs.addComponent<TestComponent>(
        e.id,
        "TestComponent_A",
        42
    );

    auto* compB = ecs.addComponent<TestComponent>(
        e.id,
        "TestComponent_B",
        44
    );

    if (compA && compB) {
        std::cout << "[Test 1] Components added successfully.\n";
    } else {
        std::cout << "[Test 1] FAILED to add components.\n";
    }

    // 3. Run one update frame
    ecs.update(0.016f);

    std::cout << "[Test 1] Finished.\n";
}
