#pragma once

class DamageAbsorbingStatus {
public:
    virtual ~DamageAbsorbingStatus() = default;
    virtual int absorbDamage(int damage) = 0;
};
