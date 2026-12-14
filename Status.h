#pragma once

#include "status_type.h"

class Status {
public:
    virtual ~Status() = 0;
    virtual StatusType getType() const = 0;
    virtual int getValue() const = 0;
    virtual bool isExpired() const = 0;
};
