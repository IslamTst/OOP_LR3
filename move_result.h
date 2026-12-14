#pragma once

enum class MoveResult {
    Success,
    Interaction,
    BlockedByStatus,
    OutsideField,
    Impassable,
    NotEnoughMovement
};
