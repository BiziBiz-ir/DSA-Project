#include "Graph.hpp"
#include <iostream>
#include <utility>

bool Graph::addNode(int /*number*/) {
    // TODO: first node becomes start_; reject duplicates.
    return false;
}

bool Graph::addEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: validate input; store in both directions.
    return false;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::hasNode(int /*number*/) const {
    // TODO
    return false;
}

void Graph::printDfsOrder() {
    // TODO: space-separated, one line; open edges only; independent runs.

}

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
    if(participants.isEmpty()){
        std::cout<<"None\n";
        return;
    } 
    for(auto person = participants.head(); person != nullptr; person = person->next){
        Node* startingPoint = nodes_.find(person->value);
        if(graphVersion_ != startingPoint->dijkstraCacheVersion){
            distanceComputation(startingPoint);
        }
    }

    Node* first = nodes_.find(participants.head()->value);
    int* cafes = new int[first->dijkstraResults.size()];
    double* scores = new double[first->dijkstraResults.size()];
    int cafeCounter = 0;
    double* dist = new double[participants.size()];
    for(auto* i = first->dijkstraResults.head(); i != nullptr; i = i->next){
        bool possible = true;
        int c = 0;                
        for(auto* j = participants.head(); j != nullptr; j = j->next){
            DynamicList<DijkstraResult>::Item* cofe = nullptr;
            for(auto* z = nodes_.find(j->value)->dijkstraResults.head(); z != nullptr; z = z->next ){
                if(z->value.destination == i->value.destination){
                    cofe = z;
                    break;
                }
            }
            if(cofe == nullptr){
                possible = false;
                break;
            }
            dist[c++] = cofe->value.distance;
        }
        if(!possible) continue;
        double avrageDistance = 0, fairScore = 0;
        double sum = 0;
        for(int x = 0 ; x < c; x++){
            sum+=dist[x];
            for(int y = x + 1; y < c;y++){
                fairScore += std::abs(dist[x] - dist[y]);
            }
        }
        if(c > 1)
            fairScore /= c * (c - 1.0) / 2.0;
        avrageDistance = sum / c;
        double score = alpha_ * fairScore + ( 1 - alpha_) * avrageDistance;
        cafes[cafeCounter] = i->value.destination;
        scores[cafeCounter++] = score;
        
    }
    delete[] dist;
    for(int i = 0 ; i < cafeCounter; i++){
        for(int j = i + 1 ; j < cafeCounter; j++){
            if(scores[i] > scores[j]){
                std::swap(scores[i], scores[j]);
                std::swap(cafes[i],cafes[j]);
            }
        }
    }

    for(int i = 0; i < cafeCounter; i++){
        if(scores[i] - scores[0] <= kScoreTolerance)
            std::cout<<cafes[i]<<' ';
    }
    if(cafeCounter == 0) std::cout<<"None";
    std::cout<<'\n';
    delete[] cafes;
    delete[] scores;        
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
    // TODO: bump graphVersion_; stale caches are detected lazily.
}

void Graph::dfs(Node* node) {
    // TODO: skip closed edges; reset visited afterwards.
    visitedReset(node);
}

void Graph::visitedReset(Node* start){
    start->visited = false;
    for(auto* i = start->edges.head(); i != nullptr; i = i ->next){
        Node* current = i ->value.target;
        if(current->visited == true)
            visitedReset(current);
    }
}

void Graph::distanceComputation(Node* node){
    node->dijkstraResults.clear();
    node->dijkstraResults.pushBack({node->number, 0});
    while(true){
        DynamicList<DijkstraResult>::Item* best = nullptr;
        for(auto* i = node -> dijkstraResults.head(); i!=  nullptr; i = i -> next){
            if(nodes_.find(i->value.destination)->visited == false && 
            (best == nullptr || best->value.distance > i->value.distance)){
                best = i;
            }
        }
        if(best == nullptr) break;
        Node* current = nodes_.find(best->value.destination);
        current->visited = true;
        
        for(auto* i = current->edges.head(); i != nullptr; i = i->next){
            if(i->value.target->visited || i->value.closed ) continue;

            int newDistance = best->value.distance + i->value.cost;
            bool f = false;
            for(auto* j = node->dijkstraResults.head(); j != nullptr; j = j->next){
                if(i->value.target == nodes_.find(j->value.destination)){
                    if(newDistance < j->value.distance)
                        j ->value.distance = newDistance;
                    f = true;
                    break;
                }
            }
            if(!f){
                node->dijkstraResults.pushBack({i->value.target->number, newDistance});
            }
        }

    }    
    visitedReset(node);
    node->dijkstraCacheVersion = graphVersion_;
}