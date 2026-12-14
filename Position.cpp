#include "Position.h"

Position::Position(int xValue, int yValue)
    : x(xValue),
      y(yValue)
{
}

int Position::getX() const {
    return x;
}

int Position::getY() const {
    return y;
}

void Position::setPosition(int xValue, int yValue) {
    x = xValue;
    y = yValue;
}
