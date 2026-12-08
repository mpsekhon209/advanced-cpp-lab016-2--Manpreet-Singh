#include "project/graph.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);
    return adjacency_.at(from).emplace(to, weight).second;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.erase(vertex) == 0) {
        return false;
    }

    for (auto& [from, neighbors] : adjacency_) {
        (void)from;
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    const auto source = adjacency_.find(from);
    return source != adjacency_.end() && source->second.erase(to) != 0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    const auto source = adjacency_.find(from);
    return source != adjacency_.end() && source->second.find(to) != source->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    const auto source = adjacency_.find(vertex);
    if (source == adjacency_.end()) {
        return result;
    }

    result.reserve(source->second.size());
    for (const auto& [neighbor, edgeWeight] : source->second) {
        (void)edgeWeight;
        result.push_back(neighbor);
    }
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    const auto source = adjacency_.find(from);
    if (source == adjacency_.end()) {
        return 0;
    }
    const auto edge = source->second.find(to);
    return edge == source->second.end() ? 0 : edge->second;
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return 0;
    }

    std::size_t result = 0;
    for (const auto& [from, adjacent] : adjacency_) {
        (void)from;
        result += adjacent.find(vertex) != adjacent.end();
    }
    return result;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    const auto it = adjacency_.find(vertex);
    return it == adjacency_.end() ? 0 : it->second.size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Vertex> result;
    if (!containsVertex(start)) {
        return result;
    }

    std::queue<Vertex> pending;
    std::unordered_set<Vertex> visited{start};
    pending.push(start);
    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);
        for (const auto& [neighbor, edgeWeight] : adjacency_.at(current)) {
            (void)edgeWeight;
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::unordered_map<Vertex, bool> visited;
    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    const auto reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    const long long infinity = std::numeric_limits<long long>::max();
    std::unordered_map<Vertex, long long> distance;
    std::unordered_map<Vertex, Vertex> previous;
    for (const auto& [vertex, adjacent] : adjacency_) {
        (void)adjacent;
        distance.emplace(vertex, infinity);
    }
    distance.at(from) = 0;

    for (std::size_t pass = 1; pass < vertexCount(); ++pass) {
        bool updated = false;
        for (const auto& [source, adjacent] : adjacency_) {
            if (distance.at(source) == infinity) {
                continue;
            }
            for (const auto& [destination, edgeWeight] : adjacent) {
                const long long candidate = distance.at(source) + edgeWeight;
                if (candidate < distance.at(destination)) {
                    distance.at(destination) = candidate;
                    previous.insert_or_assign(destination, source);
                    updated = true;
                }
            }
        }
        if (!updated) {
            break;
        }
    }

    std::queue<Vertex> affected;
    std::unordered_set<Vertex> affectedByNegativeCycle;
    for (const auto& [source, adjacent] : adjacency_) {
        if (distance.at(source) == infinity) {
            continue;
        }
        for (const auto& [destination, edgeWeight] : adjacent) {
            if (distance.at(source) + edgeWeight < distance.at(destination) &&
                affectedByNegativeCycle.insert(destination).second) {
                affected.push(destination);
            }
        }
    }

    while (!affected.empty()) {
        const Vertex current = affected.front();
        affected.pop();
        for (const auto& neighbor : neighbors(current)) {
            if (affectedByNegativeCycle.insert(neighbor).second) {
                affected.push(neighbor);
            }
        }
    }
    if (affectedByNegativeCycle.find(to) != affectedByNegativeCycle.end()) {
        throw std::domain_error("Shortest path is undefined due to a negative cycle");
    }
    if (distance.at(to) == infinity) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex current = to;; current = previous.at(current)) {
        path.push_back(current);
        if (current == from) {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    const auto order = topologicalOrder();
    const auto reversed = transpose();
    std::unordered_map<Vertex, bool> visited;
    std::vector<std::vector<Vertex>> components;

    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        if (visited[*it]) {
            continue;
        }
        auto component = reversed.dfsVisit(*it, visited);
        components.push_back(std::move(component));
    }
    return components;
}

bool Graph::isStronglyConnected() const {
    return !empty() && stronglyConnectedComponents().size() == 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Vertex> result;
    if (!containsVertex(vertex) || visited[vertex]) {
        return result;
    }

    std::vector<Vertex> pending{vertex};
    visited[vertex] = true;
    while (!pending.empty()) {
        Vertex current = pending.back();
        pending.pop_back();
        result.push_back(current);
        for (const auto& [neighbor, edgeWeight] : adjacency_.at(current)) {
            (void)edgeWeight;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                pending.push_back(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    struct Frame {
        Vertex vertex;
        std::vector<Vertex> adjacent;
        std::size_t nextNeighbor = 0;
    };

    std::unordered_set<Vertex> visited;
    std::vector<Vertex> order;
    const auto adjacentVertices = [this](const Vertex& vertex) {
        std::vector<Vertex> result;
        const auto& adjacent = adjacency_.at(vertex);
        result.reserve(adjacent.size());
        for (const auto& [neighbor, edgeWeight] : adjacent) {
            (void)edgeWeight;
            result.push_back(neighbor);
        }
        return result;
    };

    for (const auto& [start, adjacent] : adjacency_) {
        (void)adjacent;
        if (!visited.insert(start).second) {
            continue;
        }

        std::vector<Frame> pending{{start, adjacentVertices(start), 0}};
        while (!pending.empty()) {
            Frame& frame = pending.back();
            if (frame.nextNeighbor < frame.adjacent.size()) {
                const Vertex neighbor = frame.adjacent[frame.nextNeighbor++];
                if (visited.insert(neighbor).second) {
                    pending.push_back({neighbor, adjacentVertices(neighbor), 0});
                }
            } else {
                order.push_back(frame.vertex);
                pending.pop_back();
            }
        }
    }
    return order;
}

Graph Graph::transpose() const {
    Graph result;
    for (const auto& [vertex, adjacent] : adjacency_) {
        (void)adjacent;
        result.addVertex(vertex);
    }
    for (const auto& [from, adjacent] : adjacency_) {
        for (const auto& [to, edgeWeight] : adjacent) {
            result.addEdge(to, from, edgeWeight);
        }
    }
    return result;
}
