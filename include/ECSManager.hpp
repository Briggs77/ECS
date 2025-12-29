#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <cstddef>
#include <functional>

#include "Entity.hpp"
#include "Component.hpp"

class Node;      // forward declaration
class Command;   // forward declaration
class Result;    // forward declaration

class ECSManager {
public:
    using EntityId = Entity::Id;

    // Templated ctor taking a reference to a Node array AND a self-node index.
    // The compiler deduces N, so you don't have to pass a count.
    template<std::size_t N>
    ECSManager(Node (&nodes)[N], std::size_t selfNodeIndex)
        : m_nodes(nodes), m_nodeCount(N), m_selfNodeIndex(selfNodeIndex)
    {
    }

    // Caller decides the entity ID (also its name)
    Entity& createEntity(const EntityId& id);

    // ECSManager creates & owns the component, Entity just keeps a pointer.
    template<typename T, typename... Args>
    T* addComponent(const EntityId& entityId,
                    const std::string& componentId,
                    Args&&... args)
    {
        static_assert(std::is_base_of<Component, T>::value,
                      "T must derive from Component");

        auto entIt = m_entities.find(entityId);
        if (entIt == m_entities.end())
            return nullptr;

        auto& store = m_components[entityId];

        // Pass ownerId, componentId, ecs=this into component ctor
        store.emplace_back(std::make_unique<T>(
            entityId,
            componentId,
            this,
            std::forward<Args>(args)...
        ));

        T* ptr = static_cast<T*>(store.back().get());
        entIt->second.components[componentId] = ptr;
        return ptr;
    }

    Component* getComponentById(const EntityId& entityId,
                                const std::string& componentId);

    Entity* getEntity(const EntityId& id);

    void update(float dt);

    // --- Node access ---

    // Get a Node by index (0 <= index < m_nodeCount)
    Node& getNode(std::size_t index);

    std::size_t getNodeCount() const { return m_nodeCount; }
    std::size_t getSelfNodeIndex() const { return m_selfNodeIndex; }

    // Send a command to a node by index
    void sendCommandToNode(std::size_t index, const Command& cmd);

    // Send a result to a node by index
    void sendResultToNode(std::size_t index, const Result& res);

    // Subscribe to a result id on THIS ECS's self node
    void subscribeToResult(const std::string& resultId,
                           const std::function<void(const Result&)>& callback);

private:
    // ECS owns entities
    std::unordered_map<EntityId, Entity> m_entities;

    // ECS owns components; entities only keep raw pointers for convenience
    std::unordered_map<EntityId,
        std::vector<std::unique_ptr<Component>>> m_components;

    // Pointer to external array of Nodes (ECS does not own them)
    Node* m_nodes = nullptr;
    std::size_t m_nodeCount = 0;

    // Index of this ECSManager's "self" node
    std::size_t m_selfNodeIndex = 0;
};
