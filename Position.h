#pragma once

class Position {
private:
    int x;
    int y;

public:
    Position(int xValue, int yValue);

    int getX() const;
    int getY() const;

    void setPosition(int xValue, int yValue);
};
