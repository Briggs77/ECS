#include <iostream>
#include "test4.hpp"

#include "Node.hpp"
#include "ECSManager.hpp"
#include "CommandProcessor.hpp"
#include "Test3Component.hpp"
#include "TestComponent.hpp"

// ---------------------------------------------
// Test 4
// ecs1 (node 0) has Test3Component.
// ecs2 (node 1) has a plain entity.
// Test3Component on ecs1 issues a command to
// add a TestComponent on ecs2 and waits for a
// success message via Node 0.
// ---------------------------------------------
void test4() {
    std::cout << "[Test 4] Starting...\n";

    // 1) Two nodes shared by both ECSManagers
    Node nodes[2];

    // 2) ECSManagers with different self-node indices
    ECSManager ecs1(nodes, 0);  // self node 0
    ECSManager ecs2(nodes, 1);  // self node 1

    // 3) Processors: one per node/ECS pair
    CommandProcessor proc1(ecs1.getNode(0), ecs1);
    CommandProcessor proc2(ecs2.getNode(1), ecs2);

    // 4) On ECS 1: entity with Test3Component
    auto& e1 = ecs1.createEntity("ECS1_Entity");
    auto* t3 = ecs1.addComponent<Test3Component>(
        e1.id,
        "Test3Component"
    );

    if (!t3) {
        std::cout << "[Test 4] FAILED to add Test3Component on ECS1.\n";
        return;
    }

    // 5) On ECS 2: create a target entity that will receive the child component
    auto& e2 = ecs2.createEntity("ECS2_TargetEntity");

    std::cout << "[Test 4] Test3Component added on ECS1, "
                 "remote entity created on ECS2, calling makeRemoteChild()...\n";

    // 6) Component on ECS1 issues a command that will be processed on ECS2
    t3->makeRemoteChild(
        /*remoteNodeIndex*/ 1,
        /*remoteEntityId*/  "ECS2_TargetEntity"
    );

    // 7) Process commands on ECS2 (node 1)
    proc2.processAll();

    // 8) Node 0 finalizes results & triggers subscription callbacks on ECS1
    ecs1.getNode(0).stepNode();

    // 9) Tick both ECSes to see any TestComponent updates
    ecs1.update(0.016f);
    ecs2.update(0.016f);

    std::cout << "[Test 4] Finished.\n";
}
