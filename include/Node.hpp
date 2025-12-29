#pragma once

#include <queue>
#include <unordered_map>
#include <string>
#include <vector>
#include <functional>
#include <mutex>

#include "Command.hpp"
#include "Result.hpp"

class Node {
public:
    // ---- Commands ----

    // Any thread may call this to enqueue a command for this node.
    void sendCommand(const Command& cmd) {
        std::lock_guard<std::mutex> lock(m_commandMutex);
        m_commandQueue.push(cmd);
    }

    // Typically called by the "owner" thread of this node.
    bool popCommand(Command& out) {
        std::lock_guard<std::mutex> lock(m_commandMutex);
        if (m_commandQueue.empty()) return false;
        out = m_commandQueue.front();
        m_commandQueue.pop();
        return true;
    }

    // ---- Results ----

    // Any thread may call this to enqueue a result for this node.
    void sendResult(const Result& res) {
        std::lock_guard<std::mutex> lock(m_resultMutex);
        m_resultQueue.push(res);
    }

    // Drain the result queue into the result map and fire subscriptions.
    // Typically called by the "owner" thread of this node.
    void stepNode() {
        // Move queued results into a local queue to minimize time under lock
        std::queue<Result> local;
        {
            std::lock_guard<std::mutex> lock(m_resultMutex);
            std::swap(local, m_resultQueue);
        }

        while (!local.empty()) {
            Result r = local.front();
            local.pop();

            // Collect callbacks under lock, then invoke them outside.
            std::vector<std::function<void(const Result&)>> callbacks;
            {
                std::lock_guard<std::mutex> lock(m_mapMutex);
                m_resultMap[r.id] = r;

                for (auto& sub : m_subscriptions) {
                    if (sub.id == r.id && sub.callback) {
                        callbacks.push_back(sub.callback);
                    }
                }
            }

            // Fire callbacks without holding the map lock
            for (auto& cb : callbacks) {
                cb(r);
            }
        }
    }

    template<typename T>
    T* getResult(const std::string& id) {
        std::lock_guard<std::mutex> lock(m_mapMutex);
        auto it = m_resultMap.find(id);
        if (it == m_resultMap.end())
            return nullptr;
        return it->second.template get<T>();
    }

    // ---- Subscriptions ----

    // Subscribe to a particular Result.id. The callback will be invoked
    // from stepNode() on the thread that calls stepNode().
    void subscribe(const std::string& id,
                   std::function<void(const Result&)> callback)
    {
        std::lock_guard<std::mutex> lock(m_mapMutex);
        m_subscriptions.push_back(Subscription{id, std::move(callback)});
    }

private:
    bool popResult(Result& out) {
        std::lock_guard<std::mutex> lock(m_resultMutex);
        if (m_resultQueue.empty()) return false;
        out = m_resultQueue.front();
        m_resultQueue.pop();
        return true;
    }

    struct Subscription {
        std::string id;
        std::function<void(const Result&)> callback;
    };

    // Commands
    std::queue<Command> m_commandQueue;
    std::mutex          m_commandMutex;

    // Results
    std::queue<Result> m_resultQueue;
    std::mutex         m_resultMutex;

    // Result storage + subscriptions
    std::unordered_map<std::string, Result> m_resultMap;
    std::vector<Subscription>               m_subscriptions;
    std::mutex                             m_mapMutex;
};
