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
