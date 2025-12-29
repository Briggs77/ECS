#include "ECSManager.hpp"
#include "Node.hpp"
#include "Command.hpp"
#include "Result.hpp"

Entity& ECSManager::createEntity(const EntityId& id) {
    auto it = m_entities.find(id);
    if (it != m_entities.end()) {
        return it->second;
    }

    Entity e;
    e.id = id;

    auto [insertedIt, inserted] = m_entities.emplace(id, std::move(e));
    return insertedIt->second;
}

Component* ECSManager::getComponentById(const EntityId& entityId,
                                        const std::string& componentId)
{
    auto entIt = m_entities.find(entityId);
    if (entIt == m_entities.end())
        return nullptr;

    auto compIt = entIt->second.components.find(componentId);
    if (compIt == entIt->second.components.end())
        return nullptr;

    return compIt->second;
}

Entity* ECSManager::getEntity(const EntityId& id) {
    auto it = m_entities.find(id);
    if (it == m_entities.end())
        return nullptr;
    return &it->second;
}

void ECSManager::update(float dt) {
    for (auto& [entityId, comps] : m_components) {
        for (auto& c : comps) {
            c->update(dt);
        }
    }
}

Node& ECSManager::getNode(std::size_t index) {
    return m_nodes[index];
}

void ECSManager::sendCommandToNode(std::size_t index, const Command& cmd) {
    m_nodes[index].sendCommand(cmd);
}

void ECSManager::sendResultToNode(std::size_t index, const Result& res) {
    m_nodes[index].sendResult(res);
}

void ECSManager::subscribeToResult(const std::string& resultId,
                                   const std::function<void(const Result&)>& callback)
{
    // Use this ECS's self node for subscriptions
    m_nodes[m_selfNodeIndex].subscribe(resultId, callback);
}
