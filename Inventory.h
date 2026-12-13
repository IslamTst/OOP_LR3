#pragma once

#include "item_type.h"

class Robot;

class Inventory {
private:
    int healthItems;
    int energyItems;
    int attackItems;

public:
    Inventory();

    void addItem(ItemType type);
    bool useItem(ItemType type, Robot& robot);
    int getCount(ItemType type) const;
    bool setCounts(int healthCount, int energyCount, int attackCount);
};
