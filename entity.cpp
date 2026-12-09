#include "entity.h"

Zombie createZombieData(int id, ZombieType type, int lane) {
    Zombie zombie{};
    zombie.id = id;
    zombie.type = type;
    zombie.lane = lane;
    zombie.currentCell = -1;   // zombie belum berada di board
    zombie.active = true;

    if (type == ZombieType::Normal) {
        zombie.name = "Zombie Normal";
        zombie.hp = 3;
        zombie.damage = 1;
    } else if (type == ZombieType::Tank) {
        zombie.name = "Zombie Tank";
        zombie.hp = 5;
        zombie.damage = 1;
    } else {
        // zombie yang tidak dikenal ditandai sebagai data tidak valid 
        zombie.id = -1;
        zombie.active = false;
    }

    return zombie;
}

Plant createPlantData(int id, PlantType type, int lane, NodeId cellId) {
    Plant plant{};
    plant.id = id;
    plant.type = type;
    plant.lane = lane;
    plant.currentCell = cellId;

    if (type == PlantType::Peashooter) {
        plant.name = "Peashooter";
        plant.damage = 1;
        plant.hp = 2;
        plant.range = 2;
    } else if (type == PlantType::Repeater) {
        plant.name = "Repeater";
        plant.damage = 2;
        plant.hp = 2;
        plant.range = 4;
    } else {
        // plant yang tidak dikenal ditandai sebagai data yang tidak valid
        plant.id = -1;
        plant.damage = 0;
        plant.hp = 0;
        plant.range = 0;
    }

    return plant;
}
