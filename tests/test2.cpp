#include <iostream>
#include "test2.hpp"

#include "Node.hpp"
#include "ECSManager.hpp"
#include "CommandProcessor.hpp"
#include "CreateTestEntityCommand.hpp"
#include "Command.hpp"

// ---------------------------------------------
// Test 2
// Create TestEntity via CreateTestEntityCommand
// ---------------------------------------------
void test2() {
    std::cout << "[Test 2] Starting...\n";

    // 1) One node
    Node nodes[1];

    // 2) ECSManager with self-node = 0
    ECSManager ecs(nodes, 0);

    // 3) Command processor using node 0
    CommandProcessor processor(ecs.getNode(0), ecs);

    // 4) Create the command with overridden values
    CreateTestEntityCommand createCmd(
        "Entity_001",
        100,
        200
    );

    // 5) Wrap and send to node 0
    ecs.getNode(0).sendCommand(Command(createCmd));

    // 6) Process command
    processor.processAll();

    // 7) Tick components
    ecs.update(0.016f);

    std::cout << "[Test 2] Finished.\n";
}
