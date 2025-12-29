#pragma once

#include <iostream>
#include <string>

#include "Component.hpp"
#include "ECSManager.hpp"
#include "AddComponentCommand.hpp"
#include "Command.hpp"

struct Test3Component : public Component {

    Test3Component(const EntityId& owner,
                   const std::string& compId,
                   ECSManager* ecsMgr)
        : Component(owner, compId, ecsMgr)
    {
    }

    void update(float dt) override {
        (void)dt;
    }

    // -----------------------------------------------------
    // makeChild()
    // Local version (Test 3) – add TestComponent on same ECS
    // -----------------------------------------------------
    void makeChild() {
        std::cout << "[Test3Component] child test\n";

        const char* newId    = "ChildTestComponent";
        const char* resultId = "AddChild_Result_001";

        ecs->subscribeToResult(
            resultId,
            [this](const Result& res) {
                auto& mut = const_cast<Result&>(res);
                auto* payload = mut.get<AddComponentResult>();
                if (payload) {
                    std::cout << "[Test3Component] subscription: "
                              << (payload->success ? "success\n" : "failed\n");
                } else {
                    std::cout << "[Test3Component] subscription: wrong type\n";
                }
            }
        );

        AddComponentCommand cmd(
            ownerId.c_str(),
            newId,
            123,
            resultId,
            ecs->getSelfNodeIndex()  // confirmation back to self node
        );

        ecs->sendCommandToNode(ecs->getSelfNodeIndex(), Command(cmd));
    }

    // -----------------------------------------------------
    // makeRemoteChild()
    // Cross-ECS version (Test 4) – add TestComponent on
    // a DIFFERENT ECS that is driven by remoteNodeIndex.
    //
    // remoteNodeIndex: node where the command will be queued
    // remoteEntityId:  entity id on the remote ECS
    // -----------------------------------------------------
    void makeRemoteChild(std::size_t remoteNodeIndex,
                         const char* remoteEntityId) {
        std::cout << "[Test3Component] remote child test\n";

        const char* newId    = "RemoteChildTestComponent";
        const char* resultId = "AddRemoteChild_Result_001";

        // Subscribe on OUR self node for the confirmation
        ecs->subscribeToResult(
            resultId,
            [this](const Result& res) {
                auto& mut = const_cast<Result&>(res);
                auto* payload = mut.get<AddComponentResult>();
                if (payload) {
                    std::cout << "[Test3Component] remote subscription: "
                              << (payload->success ? "success\n" : "failed\n");
                } else {
                    std::cout << "[Test3Component] remote subscription: wrong type\n";
                }
            }
        );

        // Command will be executed on the ECS whose CommandProcessor
        // is bound to remoteNodeIndex, but the result will be sent
        // back to OUR self node index.
        AddComponentCommand cmd(
            remoteEntityId,           // entity on remote ECS
            newId,                    // component id on remote ECS
            777,                      // value for TestComponent
            resultId,                 // result id
            ecs->getSelfNodeIndex()   // confirmation back to OUR node
        );

        // Queue the command on the remote node
        ecs->sendCommandToNode(remoteNodeIndex, Command(cmd));
    }
};
