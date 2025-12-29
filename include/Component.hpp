#pragma once
#include <string>

class ECSManager;

struct Component {
    using EntityId = std::string;

    EntityId ownerId;
    std::string componentId;
    ECSManager* ecs = nullptr;

    Component(const EntityId& owner,
              const std::string& compId,
              ECSManager* ecsMgr)
        : ownerId(owner), componentId(compId), ecs(ecsMgr) {}

    virtual ~Component() = default;

    // Components now just get dt; they can use ecs/ownerId internally
    virtual void update(float dt) {}
};
