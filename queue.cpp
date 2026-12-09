#include "queue.h"

void createQueue(ZombieQueue& queue) {
    queue.head = Nil;
    queue.tail = Nil;
    queue.count = 0;
}

bool isEmpty(const ZombieQueue& queue) {
    return queue.head == Nil;
}

int size(const ZombieQueue& queue) {
    return queue.count;
}

adrQueue allocateQueueNode(infotype X) {
    adrQueue newNode = new QueueNode;
    newNode->info = X;
    newNode->next = Nil;
    return newNode;
}

void deallocateQueueNode(adrQueue& P) {
    delete P;
    P = Nil;
}

void enqueue(ZombieQueue& queue, infotype X) {
    adrQueue newNode = allocateQueueNode(X);

    // jika queue kosong elemen baru menjadi head, selain itu disambung ke tail 
    if (isEmpty(queue)) {
        queue.head = newNode;
    } else {
        queue.tail->next = newNode;
    }

    queue.tail = newNode;
    queue.count++;
}

infotype dequeue(ZombieQueue& queue) {
    // nilai kembali jika queue kosong 
    infotype emptyZombie{};
    emptyZombie.id = -1;
    emptyZombie.active = false;

    if (isEmpty(queue)) {
        return emptyZombie;
    }

    adrQueue removedNode = queue.head;
    infotype result = removedNode->info;
    queue.head = removedNode->next;
    deallocateQueueNode(removedNode);
    queue.count--;

    // queue menjadi kosong: tail ikut dikosongkan 
    if (queue.head == Nil) {
        queue.tail = Nil;
    }

    return result;
}

infotype front(const ZombieQueue& queue) {
    infotype emptyZombie{};
    emptyZombie.id = -1;
    emptyZombie.active = false;

    if (!isEmpty(queue)) {
        return queue.head->info;
    }

    return emptyZombie;
}

void clearQueue(ZombieQueue& queue) {
    while (!isEmpty(queue)) {
        dequeue(queue);
    }
}
