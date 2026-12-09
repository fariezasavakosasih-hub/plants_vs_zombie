#ifndef ENTITY_H_INCLUDED
#define ENTITY_H_INCLUDED

#include <string>

#define Nil nullptr

const int MAX_ACTIVE_ZOMBIES = 9;
const int NUM_LANES = 3;
const int CELLS_PER_LANE = 5;
const int HOUSE_NODE_ID = 16;
using NodeId = int;

enum class PlantType {
    Peashooter,
    Repeater
};

enum class ZombieType {
    Normal,
    Tank
};

enum class EdgeType {
    Movement,
    AttackRange
};

struct Zombie {
    int id;
    ZombieType type;
    std::string name;
    int hp;
    int damage;
    int lane;
    NodeId currentCell;
    bool active;
};

struct Plant {
    int id;
    PlantType type;
    std::string name;
    int damage;
    int hp;
    int range;
    int lane;
    NodeId currentCell;
};

struct Cell {
    NodeId id;
    int lane;
    int position;
    bool isHouse;
    bool hasPlant;
    Plant plant;
};

/* ======================= KONSTRUKTOR DATA ======================= */

/******** pembentukan data zombie ********/
Zombie createZombieData(int id, ZombieType type, int lane);

/******** pembentukan data plant ********/
Plant createPlantData(int id, PlantType type, int lane, NodeId cellId);

#endif // ENTITY_H_INCLUDED
