#pragma once

class SimpleTurnEndStatus {
public:
    virtual ~SimpleTurnEndStatus() = default;
    virtual void onTurnEnd() = 0;
};
