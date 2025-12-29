#pragma once

#include "Node.hpp"
#include "ECSManager.hpp"

class CommandProcessor {
public:
    CommandProcessor(Node& node, ECSManager& ecs)
        : m_node(node), m_ecs(ecs) {}

    // Process all pending commands
    void processAll() {
        Command cmd;
        while (m_node.popCommand(cmd)) {
            processCommand(cmd);
        }
    }

    void processCommand(Command& command) {
        command.execute(m_ecs);
        // If commands need to send results, they can do it
        // inside execute() using ECS hooks or direct Node access later.
    }

private:
    Node& m_node;
    ECSManager& m_ecs;
};
