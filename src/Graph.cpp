#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int number) {
    // TODO: first node becomes start_; reject duplicates.
    if (!nodes_.find(number)){
        Node* node = new Node(number);
        if (start_ == nullptr) {
            start_ = node;
        }
        nodes_.insert(node);
        return true;
    }else {
        return false;
    }
}

bool Graph::addEdge(int a, int b, int cost) {
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    if ((a != b) and (cost >= 0) and
    (first != nullptr) and (second != nullptr)) {
        for (auto* item = first->edges.head(); item != nullptr; item = item->next) {
            if (item->value.target == second) {
                return false;
            }
        }
        first->edges.pushBack(Edge{second, cost});
        second->edges.pushBack(Edge{first, cost});
        return true; 
    }else {
        return false;
    }

}

bool Graph::removeEdge(int a, int b) {
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    if (first == nullptr or second == nullptr) {
        return false;
    }

    Edge* forwardEdge = findEdge(first, second);
    Edge* backwardEdge = findEdge(second, first);

    if (forwardEdge == nullptr or backwardEdge == nullptr) {
        return false;
    }

    first->edges.removeFirstIf([second](const Edge& edge) {
    return edge.target == second;});
    second->edges.removeFirstIf([first](const Edge& edge) {
    return edge.target == first;});
    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int a, int b, int cost) {
    // TODO: keep open/closed state; invalidate cache on real change.
    if (cost < 0) {
        return false;
    }

    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    if (first == nullptr or second == nullptr) {
        return false;
    }

    Edge* forwardEdge = findEdge(first, second);
    Edge* backwardEdge = findEdge(second, first);

    if (forwardEdge == nullptr or backwardEdge == nullptr) {
        return false;
    }

    if (forwardEdge->cost == cost) {
        return true;
    }

    forwardEdge->cost = cost;
    backwardEdge->cost = cost;
    invalidateDijkstraCache();
    return true;
}

bool Graph::closeEdge(int a, int b) {
    // TODO: keep cost; invalidate cache on real change.
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    if (first == nullptr or second == nullptr) {
        return false;
    }

    Edge* forwardEdge = findEdge(first, second);
    Edge* backwardEdge = findEdge(second, first);
    
    if ((forwardEdge == nullptr ) or (backwardEdge == nullptr)) {
        return false;
    }

    if (forwardEdge->closed) {
        return true;
    }

    forwardEdge->closed = true;
    backwardEdge->closed = true;
    invalidateDijkstraCache();
    return true; 
}

bool Graph::openEdge(int a, int b) {
    // TODO: keep cost; invalidate cache on real change.
    Node* first = nodes_.find(a);
    Node* second = nodes_.find(b);

    if (first == nullptr or second == nullptr) {
        return false;
    }

    Edge* forwardEdge = findEdge(first, second);
    Edge* backwardEdge = findEdge(second, first);
    
    if ((forwardEdge == nullptr ) or (backwardEdge == nullptr)) {
        return false;
    }

    if (!forwardEdge->closed) {
        return true;
    }

    forwardEdge->closed = false;
    backwardEdge->closed = false;
    invalidateDijkstraCache();
    return true; 
}

bool Graph::hasNode(int number) const {
    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.

    if (start_ == nullptr) {
        std::cout << "\n";
        return;
    }
    std::cout << start_->number;
    dfs(start_);
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    alpha_ = 1.0;
}

bool Graph::setWeightedMode(double alpha) {
    if (alpha < 0 or alpha > 1) {
        return false;
    }
    alpha_ = alpha;
    return true;
}

void Graph::invalidateDijkstraCache() {
    // TODO: bump graphVersion_; stale caches are detected lazily.
    graphVersion_++;
}

void Graph::dfs(Node* node) {
    // TODO: skip closed edges; reset visited afterwards.
    node->visited = true;
    if (node != start_) {
        std::cout << " " << node->number; 
    }

    for (auto* item = node->edges.head(); item != nullptr; item = item->next) {
        if ((!item->value.closed) and (!item->value.target->visited)) {
            dfs(item->value.target);
        }
    }
}

void  Graph::resetVisited(Node* node) {
    node->visited = false;

    for (auto* item = node->edges.head(); item != nullptr; item = item->next) {
        if ((!item->value.closed) and (item->value.target->visited)) {
            resetVisited(item->value.target);
        }
    }
}

Edge* findEdge(Node* a, Node* b) {
    for(auto* item = a->edges.head(); item != nullptr; item = item->next) {
        if (item->value.target = b) {
            return &item->value;
        }
        return nullptr;
    }
}