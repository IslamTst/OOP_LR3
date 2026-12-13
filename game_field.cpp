#include "game_field.h"
#include "constants.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

GameField::GameField(int widthValue, int heightValue)
    : width(std::clamp(widthValue, GameConstants::MIN_FIELD_SIZE, GameConstants::MAX_FIELD_SIZE)),
      height(std::clamp(heightValue, GameConstants::MIN_FIELD_SIZE, GameConstants::MAX_FIELD_SIZE))
{
    for (int y = 0; y < height; y++) {
        std::vector<Cell> row;

        for (int x = 0; x < width; x++) {
            row.push_back(Cell(true, GameConstants::DEFAULT_CELL_MOVEMENT_COST));
        }

        cells.push_back(row);
    }
}

Cell& GameField::getCell(int x, int y) {
    if (!isInside(x, y)) {
        throw std::out_of_range("Cell is outside the field");
    }

    return cells[y][x];
}

const Cell& GameField::getCell(int x, int y) const {
    if (!isInside(x, y)) {
        throw std::out_of_range("Cell is outside the field");
    }

    return cells[y][x];
}

bool GameField::isInside(int x, int y) const {
    return x >= 0 && x < width &&
           y >= 0 && y < height;
}

int GameField::getWidth() const {
    return width;
}

int GameField::getHeight() const {
    return height;
}

void GameField::generateStatuses() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Cell& cell = cells[y][x];

            if (!cell.isPassable() || cell.isFactoryPart()) {
                continue;
            }

            int roll = std::rand() % 100;
            int statusCount = 0;

            if (roll < GameConstants::STATUS_ZERO_CHANCE) {
                statusCount = 0;
            }
            else if (roll < GameConstants::STATUS_ZERO_CHANCE +
                            GameConstants::STATUS_ONE_CHANCE) {
                statusCount = 1;
            }
            else {
                statusCount = 2;
            }

            for (int i = 0; i < statusCount; i++) {
                int randomType = std::rand() % GameConstants::STATUS_TYPE_COUNT;
                cell.addStatus(static_cast<StatusType>(randomType));
            }
        }
    }
}
