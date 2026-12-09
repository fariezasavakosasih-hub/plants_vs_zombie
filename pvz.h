#ifndef PVZ_H_INCLUDED
#define PVZ_H_INCLUDED

#include "entity.h"
#include "queue.h"
#include "graph.h"

struct Wave {
    int number;
    ZombieType zombieTypes[3];
    int lanes[3];
    int zombieCount;
};

struct GameState {
    int currentWave;
    int maxWaves;
    int houseHp;
    bool waveActive;
    bool gameover;
    bool victory;
};

struct GameManager {
    BoardGraph board;
    ZombieQueue waveQueue;
    Zombie activeZombies[MAX_ACTIVE_ZOMBIES];
    int activeZombieCount;
    int plantIdCounter;
    int zombieIdCounter;
    GameState state;
};

void initGame(GameManager& game);
void displayBoard(const GameManager& game);
void displayStatus(const GameManager& game);

bool createWave(GameManager& game, int waveNumber);
bool plantAt(GameManager& game, int lane, int column, PlantType plantType);
bool removePlantAt(GameManager& game, int lane, int column);

void spawnZombieFromQueue(GameManager& game);
void zombieAttackPlant(Zombie& zombie, adrNode plantNode);
void advanceZombies(GameManager& game);
void plantsAttack(GameManager& game);
void removeDefeatedZombies(GameManager& game);

void checkGameStatus(GameManager& game);
void executeTurn(GameManager& game);

#endif // !PVZ_H_INCLUDED
