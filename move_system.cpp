#include "move_system.h"
#include "status_type.h"

bool MovementSystem::placeRobot(Robot& robot, GameField& field) {
    int x = robot.getX();
    int y = robot.getY();

    if (!field.isInside(x, y)) {
        return false;
    }

    Cell& cell = field.getCell(x, y);

    if (!cell.isPassable() || cell.isOccupied()) {
        return false;
    }

    cell.setOccupant(&robot);
    return true;
}

MoveResult MovementSystem::moveRobot(
    Robot& robot,
    GameField& field,
    int dx,
    int dy
) {
    if (!robot.canMove()) {
        return MoveResult::BlockedByStatus;
    }

    int oldX = robot.getX();
    int oldY = robot.getY();
    int newX = oldX + dx;
    int newY = oldY + dy;

    if (!field.isInside(newX, newY)) {
        return MoveResult::OutsideField;
    }

    Cell& targetCell = field.getCell(newX, newY);

    if (!targetCell.isPassable()) {
        return MoveResult::Impassable;
    }

    int movementCost = targetCell.getMovementCost();
    if (!robot.spendMovement(movementCost)) {
        return MoveResult::NotEnoughMovement;
    }

    if (targetCell.isOccupied()) {
        Robot* otherRobot = targetCell.getOccupant();
        robot.interact(*otherRobot);

        if (!otherRobot->isAlive()) {
            targetCell.setOccupant(nullptr);
        }

        return MoveResult::Interaction;
    }

    field.getCell(oldX, oldY).setOccupant(nullptr);
    targetCell.setOccupant(&robot);
    robot.setPosition(newX, newY);

    StatusType statusType;
    if (targetCell.takeRandomStatus(statusType)) {
        robot.addStatus(statusType);
    }

    return MoveResult::Success;
}
