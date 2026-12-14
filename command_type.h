#pragma once

enum class CommandType {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    UseAbility,
    UseInventory,
    NextRenderMode,
    EndTurn,
    Save,
    Load,
    ExitToMenu,
    Invalid
};
