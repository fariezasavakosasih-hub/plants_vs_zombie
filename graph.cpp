#include "graph.h"

#include <iostream>
using namespace std;

void createGraph(BoardGraph& graph) {
    graph.firstNode = Nil;
}

adrNode allocateNode(infoGraph X) {
    adrNode newNode = new GraphNode;
    newNode->info = X;
    newNode->firstEdge = Nil;
    newNode->nextNode = Nil;
    return newNode;
}

void deallocateNode(adrNode& N) {
    delete N;
    N = Nil;
}

adrEdge allocateEdge(NodeId toId, EdgeType type) {
    adrEdge newEdge = new EdgeNode;
    newEdge->toNodeId = toId;
    newEdge->type = type;
    newEdge->nextEdge = Nil;
    return newEdge;
}

void deallocateEdge(adrEdge& E) {
    delete E;
    E = Nil;
}

bool addNode(BoardGraph& graph, infoGraph X) {
    if (findNode(graph, X.id) != Nil) {
        return false;
    }

    adrNode newNode = allocateNode(X);

    if (graph.firstNode == Nil) {
        graph.firstNode = newNode;
    } else {
        adrNode current = graph.firstNode;
        while (current->nextNode != Nil) {
            current = current->nextNode;
        }
        current->nextNode = newNode;
    }

    return true;
}

adrNode findNode(BoardGraph& graph, NodeId id) {
    adrNode current = graph.firstNode;

    while (current != Nil) {
        if (current->info.id == id) {
            return current;
        }
        current = current->nextNode;
    }

    return Nil;
}

const GraphNode* findNode(const BoardGraph& graph, NodeId id) {
    const GraphNode* current = graph.firstNode;
    while (current != Nil) {
        if (current->info.id == id) {
            return current;
        }
        current = current->nextNode;
    }
    return Nil;
}

bool addEdge(BoardGraph& graph, NodeId fromId, NodeId toId, EdgeType type) {
    if (type != EdgeType::Movement && type != EdgeType::AttackRange) {
        return false;
    }

    adrNode origin = findNode(graph, fromId);
    adrNode destination = findNode(graph, toId);

    if (origin == Nil || destination == Nil || fromId == toId) {
        return false;
    }

    adrEdge current = origin->firstEdge;
    adrEdge previous = Nil;

    while (current != Nil) {
        if (current->toNodeId == toId && current->type == type) {
            return false;
        }
        previous = current;
        current = current->nextEdge;
    }

    adrEdge newEdge = allocateEdge(toId, type);

    if (previous == Nil) {
        origin->firstEdge = newEdge;
    } else {
        previous->nextEdge = newEdge;
    }

    return true;
}

bool getMovementNeighbor(const BoardGraph& graph, NodeId fromId, NodeId& toId) {
    const GraphNode* current = findNode(graph, fromId);
    if (current == Nil) {
        return false;
    }

    /* ambil edge Movement pertama; edge AttackRange diabaikan */
    for (const EdgeNode* edge = current->firstEdge; edge != Nil;
         edge = edge->nextEdge) {
        if (edge->type == EdgeType::Movement) {
            toId = edge->toNodeId;
            return true;
        }
    }

    return false;
}

bool hasAttackRangeEdge(const BoardGraph& graph, NodeId fromId, NodeId targetId) {
    const GraphNode* current = findNode(graph, fromId);
    if (current == Nil) {
        return false;
    }

    for (const EdgeNode* edge = current->firstEdge; edge != Nil;
         edge = edge->nextEdge) {
        if (edge->toNodeId == targetId &&
            edge->type == EdgeType::AttackRange) {
            return true;
        }
    }
    return false;
}

NodeId cellId(int lane, int column) {
    if (lane < 1 || lane > NUM_LANES ||
        column < 1 || column > CELLS_PER_LANE) {
        return -1;
    }
    return 1 + (lane - 1) * CELLS_PER_LANE + (column - 1);
}

int getNextNode(const BoardGraph& graph, NodeId currentId) {
    NodeId nextId = -1;
    return getMovementNeighbor(graph, currentId, nextId) ? nextId : -1;
}

void traverseLane(const BoardGraph& graph, int laneNumber) {
    int currentId = cellId(laneNumber, 1);
    cout << "Spawn";

    for (int step = 0; step <= CELLS_PER_LANE; step++) {
        const GraphNode* current = findNode(graph, currentId);
        if (current == Nil) {
            break;
        }

        if (current->info.isHouse) {
            cout << " -> [HOUSE]";
            break;
        }

        cout << " -> Cell " << current->info.id;
        currentId = getNextNode(graph, currentId);
        if (currentId == -1) {
            break;
        }
    }

    cout << endl;
}

void displayGraph(const BoardGraph& graph) {
    cout << "\n=== JALUR GRAPH ===" << endl;
    for (int lane = 1; lane <= NUM_LANES; lane++) {
        cout << "Lane " << lane << ": ";
        traverseLane(graph, lane);
    }
}

void clearGraph(BoardGraph& graph) {
    adrNode current = graph.firstNode;

    while (current != Nil) {
        adrNode nextNode = current->nextNode;
        adrEdge edge = current->firstEdge;
        
        while (edge != Nil) {
            adrEdge nextEdge = edge->nextEdge;
            deallocateEdge(edge);
            edge = nextEdge;
        }

        deallocateNode(current);
        current = nextNode;
    }

    graph.firstNode = Nil;
}
