#pragma once
#include <iostream>
#include "Component.hpp"

struct TestComponent : public Component {
    int value = 0;

    TestComponent(const EntityId& owner,
                  const std::string& compId,
                  ECSManager* ecsMgr,
                  int v = 0)
        : Component(owner, compId, ecsMgr),
          value(v)
    {}

    void update(float dt) override {
        std::cout << "[TestComponent] owner=" << ownerId
                  << " component=" << componentId
                  << " value=" << value
                  << " dt=" << dt << "\n";
    }
};
