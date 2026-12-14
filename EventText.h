#pragma once

#include <string>
#include "GameEvent.h"
#include "ActionResult.h"

std::string eventText(const GameEvent& event);
const char* actionText(ActionResult result);
