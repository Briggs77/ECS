#include <iostream>
#include "test3.hpp"

#include "Node.hpp"
#include "ECSManager.hpp"
#include "CommandProcessor.hpp"
#include "Test3Component.hpp"

// ---------------------------------------------
// Test 3
// Test3Component subscribes + sends AddComponentCommand
// ---------------------------------------------
void test3() {
    std::cout << "[Test 3] Starting...\n";

    // 1) One node
    Node nodes[1];

    // 2) ECSManager with self-node = 0
    ECSManager ecs(nodes, 0);

    // 3) CommandProcessor attached to node 0
    CommandProcessor processor(ecs.getNode(0), ecs);

    // 4) Create entity with Test3Component
    auto& e = ecs.createEntity("Entity_003");

    auto* t3 = ecs.addComponent<Test3Component>(
        e.id,
        "Test3Component"
    );

    if (!t3) {
        std::cout << "[Test 3] FAILED to add Test3Component.\n";
        return;
    }

    std::cout << "[Test 3] Test3Component added, calling makeChild()...\n";

    // 5) This will subscribe + send AddComponentCommand
    t3->makeChild();

    // 6) Process all commands (AddComponentCommand executes here)
    processor.processAll();

    // 7) Node finalizes results & triggers subscription callbacks
    ecs.getNode(0).stepNode();

    // 8) Tick the ECS normally
    ecs.update(0.016f);

    std::cout << "[Test 3] Finished.\n";
}
