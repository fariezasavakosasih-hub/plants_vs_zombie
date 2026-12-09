#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

#include "entity.h"

typedef Cell infoGraph;
typedef struct EdgeNode *adrEdge;
typedef struct GraphNode *adrNode;

struct EdgeNode {
    NodeId toNodeId;
    EdgeType type;
    adrEdge nextEdge;
};

struct GraphNode {
    infoGraph info;
    adrEdge firstEdge;
    adrNode nextNode;
};

struct BoardGraph {
    adrNode firstNode;
};


void createGraph(BoardGraph& graph);

adrNode allocateNode(infoGraph X);
void deallocateNode(adrNode& N);
adrEdge allocateEdge(NodeId toId, EdgeType type);
void deallocateEdge(adrEdge& E);

bool addNode(BoardGraph& graph, infoGraph X);
adrNode findNode(BoardGraph& graph, NodeId id);
const GraphNode* findNode(const BoardGraph& graph, NodeId id);
bool addEdge(BoardGraph& graph, NodeId fromId, NodeId toId, EdgeType type);

bool getMovementNeighbor(const BoardGraph& graph, NodeId fromId, NodeId& toId);
bool hasAttackRangeEdge(const BoardGraph& graph, NodeId fromId, NodeId targetId);
NodeId cellId(int lane, int column);
int getNextNode(const BoardGraph& graph, NodeId currentId);

void traverseLane(const BoardGraph& graph, int laneNumber);
void displayGraph(const BoardGraph& graph);
void clearGraph(BoardGraph& graph);

#endif // GRAPH_H_INCLUDED
