#pragma once

#include <vector>
#include "Cell.h"

class GameField {
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;

public:
    GameField(int widthValue, int heightValue);

    Cell& getCell(int x, int y);
    const Cell& getCell(int x, int y) const;
    bool isInside(int x, int y) const;

    int getWidth() const;
    int getHeight() const;

    void generateStatuses();
};
