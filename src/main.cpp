#include <iostream>
#include <string>

#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

int main() {
    //|||////////////////////////////////////////|||
    //|||Initializing Graph                      |||
    //|||////////////////////////////////////////|||
    int nodeCount = 0;
    int edgeCount = 0;
    std::cin >> nodeCount >> edgeCount;

    Graph graph;  // creating graph


    for (int i = 0; i < nodeCount; ++i) { //getting nodes
        int number;
        std::cin >> number;
        graph.addNode(number);
    }
    for (int i = 0; i < edgeCount; ++i) { //getting edges
        int a, b, cost;
        std::cin >> a >> b >> cost;
        graph.addEdge(a, b, cost);
    }

    DynamicList<int> participant = DynamicList<int>(); // creating participant DynamicList


    //|||////////////////////////////////////////|||
    //|||Getting Commands (Program Main Loop)    |||
    //|||////////////////////////////////////////|||
    std::string command;
    while (std::cin >> command) {

        if (command == "exit") {         // exit loop
            break;
        } 

        else if (command == "test") {    // print DFS order for graph
            graph.printDfsOrder();
        } 

        else if (command == "join") {   // adding a participant
            int node;
            std::cin >> node;
        
            if(!graph.hasNode(node)) {
                std::cerr << "Error: unknown cafe\n";
                continue;
            }

            bool alreadyJoined = false;

            for (auto* item = participant.head();  
                 item != nullptr;
                 item = item->next) {

                if (item->value == node) {
                    alreadyJoined = true;
                    break;
                }
            }

            if (alreadyJoined) {
                std::cerr << "Error: participant already joined\n";
                continue;
            }
            
            participant.pushBack(node);
            graph.printFairMeetingNodes(participant);
        } 

        else if (command == "left") {       // removing a participant
             int node;
            std::cin >> node;

            if (!graph.hasNode(node)) {
                std::cerr << "Error: unknown cafe\n";
                continue;
            }

            bool foundParticipant = false;

            for (auto* item = participant.head();
                 item != nullptr;
                 item = item->next) {

                if (item->value == node) {
                    foundParticipant = true;
                    break;
                }
            }

            if (!foundParticipant) {
                std::cerr << "Error: unknown participant\n";
                continue;
            }

            participant.removeFirstIf(
                [node](const int& value) {
                    return value == node;
                }
            );

            graph.printFairMeetingNodes(participant);
        }

        //|||////////////////////////////////////////|||
        //|||Edge Commands                           |||
        //|||////////////////////////////////////////|||

        else if (command == "update") {  // update an edge cost
            int u = 0, v = 0, cost = 0;
            std::cin >> u >> v >> cost;
            
            if (!graph.updateEdge(u, v, cost)) {
                std::cerr << "Error: cannot update edge\n";
                continue;
            }

            graph.printFairMeetingNodes(participant);  
        }
        
        else if (command == "close") {      // close an edge
            int u = 0, v = 0;
            std::cin >> u >> v;
            if (!graph.closeEdge(u, v)) {
                std::cerr << "Error: cannot close edge\n";
                continue;
            }

            graph.printFairMeetingNodes(participant);
        } 

        else if (command == "open") {       // open an edge
            int u = 0, v = 0;
            std::cin >> u >> v;
            
            if (!graph.openEdge(u, v)) {
                std::cerr << "Error: cannot open edge\n";
                continue;
            }

            graph.printFairMeetingNodes(participant);
        }

        else if (command == "add") {        // add an edge 
            int u, v, cost;
            std::cin >> u >> v >> cost;

            if (!graph.addEdge(u, v, cost)) {
                std::cerr << "Error: cannot add edge\n";
                continue;
            }

            graph.printFairMeetingNodes(participant);
        }

        else if (command == "remove") {     // remove and edge
            int u, v;
            std::cin >> u >> v;

            if (!graph.removeEdge(u, v)) {
                std::cerr << "Error: cannot remove edge\n";
                continue;
            }

            graph.printFairMeetingNodes(participant);
        }

        else if (command == "mode") {       // change meeting mode
            std::string mode;
            std::cin >> mode;

            if (mode == "fair") {           // set fair
                graph.setFairMode();

                graph.printFairMeetingNodes(participant);
                
            } else if (mode == "weighted") {    // set weighted
                double alpha;
                std::cin >> alpha;

                if (!graph.setWeightedMode(alpha)) {
                    std::cerr << "Error: invalid alpha\n";
                    continue;
                }

                graph.printFairMeetingNodes(participant);

            } else {        // unknown mode
                std::cerr << "Error: unknown mode\n";
            }
        }

        else {      // unknown command
            std::cerr << "Error: unknown command\n";
        }
    }
    return 0;
}
