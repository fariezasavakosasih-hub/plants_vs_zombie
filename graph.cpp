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
    /* ID node harus unik */
    if (findNode(graph, X.id) != Nil) {
        return false;
    }

    adrNode newNode = allocateNode(X);

    /* sisipkan di akhir list node */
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
