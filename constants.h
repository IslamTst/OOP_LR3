#pragma once

namespace GameConstants {
  
    inline constexpr int INITIAL_HEALTH = 100;
    inline constexpr int INITIAL_ATTACK = 20;
    inline constexpr int INITIAL_ENERGY = 50;
    inline constexpr int INITIAL_SPEED = 3;
    inline constexpr int INITIAL_VISIBILITY_RANGE = 2;



    inline constexpr int INITIAL_EXPERIENCE = 0;
    inline constexpr int INITIAL_EXPERIENCE_TO_RANK_UP = 100;
    inline constexpr int INITIAL_RANK = 1;



    inline constexpr int ENERGY_RECOVERY = 10;
    inline constexpr int HEAL_AMOUNT = 20;
    inline constexpr int EXPERIENCE_FOR_KILL = 50;


    inline constexpr int RANK_HEALTH_INCREASE = 20;
    inline constexpr int RANK_ATTACK_INCREASE = 5;
    inline constexpr int RANK_ENERGY_INCREASE = 10;
    inline constexpr int RANK_EXPERIENCE_THRESHOLD_INCREASE = 50;

    inline constexpr int MIN_FIELD_SIZE = 3;
    inline constexpr int MAX_FIELD_SIZE = 20;
    inline constexpr int DEFAULT_CELL_MOVEMENT_COST = 1;

    inline constexpr int FIELD_WIDTH = 7;
    inline constexpr int FIELD_HEIGHT = 7;

    inline constexpr int WALL_X = 5;
    inline constexpr int WALL_Y = 1;

    inline constexpr int SLOW_CELL_X = 4;
    inline constexpr int SLOW_CELL_Y = 5;
    inline constexpr int SLOW_CELL_MOVEMENT_COST = 2;



    inline constexpr int PLAYER_START_X = 1;
    inline constexpr int PLAYER_START_Y = 1;
    inline constexpr int ENEMY_START_X = 6;
    inline constexpr int ENEMY_START_Y = 6;

    
    inline constexpr int FACTORY_X = 3;
    inline constexpr int FACTORY_Y = 2;
    
    inline constexpr int FACTORY_SIZE = 2;
    inline constexpr int FACTORY_SPAWN_INTERVAL = 3;
    inline constexpr int FACTORY_SPAWN_PADDING = 1;
    inline constexpr int MIN_SPAWN_INTERVAL = 1;

    inline constexpr int AREA_ATTACK_RADIUS = 1;
    inline constexpr int AREA_ATTACK_RADIUS_UPGRADE = 1;
    inline constexpr int AREA_ATTACK_ENERGY_COST = 15;


    inline constexpr int RANGED_ATTACK_RADIUS = 3;
    inline constexpr int RANGED_ATTACK_INITIAL_BONUS = 10;
    inline constexpr int RANGED_ATTACK_DAMAGE_UPGRADE = 10;
    inline constexpr int RANGED_ATTACK_ENERGY_COST = 12;

    inline constexpr int ABILITY_HEAL_AMOUNT = 25;
    inline constexpr int HEAL_ABILITY_UPGRADE = 10;
    inline constexpr int HEAL_ABILITY_ENERGY_COST = 10;

    inline constexpr int TELEPORT_RADIUS = 5;
    inline constexpr int TELEPORT_ENERGY_COST = 20;
    inline constexpr int TELEPORT_COST_REDUCTION = 3;
    inline constexpr int MIN_ABILITY_ENERGY_COST = 1;

    inline constexpr int SLOW_DEFAULT_TURNS = 1;
    inline constexpr int BURNING_DEFAULT_TURNS = 3;
    inline constexpr int BURNING_DAMAGE = 8;
    inline constexpr int SHIELD_DEFAULT_AMOUNT = 20;

    inline constexpr int STATUS_ZERO_CHANCE = 70;
    inline constexpr int STATUS_ONE_CHANCE = 25;
    inline constexpr int STATUS_TYPE_COUNT = 7;

    inline constexpr int HEALTH_ITEM_RESTORE = 30;
    inline constexpr int ENERGY_ITEM_RESTORE = 25;
    inline constexpr int ATTACK_ITEM_BONUS = 10;
    inline constexpr int ATTACK_ITEM_DURATION = 1;
}
