#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

#include "test5.hpp"

#include "Node.hpp"
#include "ECSManager.hpp"
#include "CommandProcessor.hpp"
#include "Test3Component.hpp"
#include "TestComponent.hpp"

// ---------------------------------------------
// Test 5
// - Nodes are created in main/test5().
// - Thread 1 runs ECS1 on node 0.
// - Thread 2 runs ECS2 on node 1.
// - ECS1's Test3Component sends a remote add-
//   component command to ECS2 and waits for a
//   success result back on its own node.
// ---------------------------------------------
void test5() {
    std::cout << "[Test 5] Starting...\n";

    // 1) Shared nodes (created in main thread)
    Node nodes[2];

    std::atomic<bool> ecs2Ready{false};
    std::atomic<bool> stop{false};

    // 2) Thread 2: ECS2 on node 1
    std::thread t2([&]() {
        ECSManager ecs2(nodes, 1);                 // self-node = 1
        CommandProcessor proc2(ecs2.getNode(1), ecs2);

        auto& e2 = ecs2.createEntity("ECS2_TargetEntity");

        ecs2Ready.store(true, std::memory_order_release);

        // Simple loop to process commands and update ECS2
        for (int i = 0; i < 5 && !stop.load(std::memory_order_acquire); ++i) {
            proc2.processAll();
            ecs2.update(0.016f);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    });

    // 3) Thread 1: ECS1 on node 0
    std::thread t1([&]() {
        // Wait for ECS2 to be ready (entity created)
        while (!ecs2Ready.load(std::memory_order_acquire)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        ECSManager ecs1(nodes, 0);                 // self-node = 0
        CommandProcessor proc1(ecs1.getNode(0), ecs1);

        auto& e1 = ecs1.createEntity("ECS1_Entity");
        auto* t3 = ecs1.addComponent<Test3Component>(
            e1.id,
            "Test3Component"
        );

        if (!t3) {
            std::cout << "[Test 5] FAILED to add Test3Component on ECS1.\n";
            stop.store(true, std::memory_order_release);
            return;
        }

        std::cout << "[Test 5] ECS1 Test3Component created, "
                     "sending remote child command...\n";

        // ECS1 sends the initial start command: remote add-component on ECS2
        t3->makeRemoteChild(
            /*remoteNodeIndex*/ 1,
            /*remoteEntityId*/  "ECS2_TargetEntity"
        );

        // Run loop: process commands, results, updates
        for (int i = 0; i < 5 && !stop.load(std::memory_order_acquire); ++i) {
            proc1.processAll();
            ecs1.getNode(0).stepNode();   // fire subscriptions
            ecs1.update(0.016f);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        stop.store(true, std::memory_order_release);
    });

    t1.join();
    t2.join();

    std::cout << "[Test 5] Finished.\n";
}
