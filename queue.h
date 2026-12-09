#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED

#include "entity.h"

typedef Zombie infotype;
typedef struct QueueNode *adrQueue;

struct QueueNode {
    infotype info;
    adrQueue next;
};

struct ZombieQueue {
    adrQueue head;
    adrQueue tail;
    int count;
};

void createQueue(ZombieQueue& queue);
bool isEmpty(const ZombieQueue& queue);
int size(const ZombieQueue& queue);

adrQueue allocateQueueNode(infotype X);
void deallocateQueueNode(adrQueue& P);

void enqueue(ZombieQueue& queue, infotype X);
infotype dequeue(ZombieQueue& queue);
infotype front(const ZombieQueue& queue);
void clearQueue(ZombieQueue& queue);

#endif // QUEUE_H_INCLUDED
