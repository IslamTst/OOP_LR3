#include "Robot.h"
#include "constants.h"
#include "Ability.h"
#include "SelfAbility.h"
#include "AreaAbility.h"
#include "RobotTargetAbility.h"
#include "CellTargetAbility.h"
#include "AreaAttack.h"
#include "RangedAttack.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "Status.h"
#include "StackableStatus.h"
#include "SimpleTurnEndStatus.h"
#include "RobotTurnEndStatus.h"
#include "MovementBlockingStatus.h"
#include "AbilityBlockingStatus.h"
#include "DamageAbsorbingStatus.h"
#include "AppliedStatus.h"
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"
#include "ItemReceivingStatus.h"
#include "Inventory.h"
#include "game_field.h"
#include <algorithm>


Robot::Robot(bool enemyStatus, int startX, int startY)
    : health(GameConstants::INITIAL_HEALTH),
      maxHealth(GameConstants::INITIAL_HEALTH),
      attack(GameConstants::INITIAL_ATTACK),
      energy(GameConstants::INITIAL_ENERGY),
      maxEnergy(GameConstants::INITIAL_ENERGY),
      speed(GameConstants::INITIAL_SPEED),
      movementPoints(GameConstants::INITIAL_SPEED),
      experience(GameConstants::INITIAL_EXPERIENCE),
      experienceToRankUp(GameConstants::INITIAL_EXPERIENCE_TO_RANK_UP),
      rank(GameConstants::INITIAL_RANK),
      isEnemy(enemyStatus),
      position(startX, startY),
      visibilityRange(GameConstants::INITIAL_VISIBILITY_RANGE),
      inventory(nullptr),
      pendingRankChoices(0),
      temporaryAttackBonus(0),
      temporaryAttackTurns(0)
{
    if (!isEnemy) {
        inventory = new Inventory();
    }
}


Robot::~Robot() {
    clearAbilities();
    clearStatusesInternal();
    delete inventory;
}

void Robot::clearAbilities() {
    for (Ability* ability : abilities) {
        delete ability;
    }
    abilities.clear();
}

void Robot::clearStatusesInternal() {
    for (Status* status : statuses) {
        delete status;
    }
    statuses.clear();
}


int Robot::getHealth() const {
    return health;
}

int Robot::getMaxHealth() const {
    return maxHealth;
}

void Robot::changeHealth(int amount) {
    health = std::clamp(health + amount, 0, maxHealth);
}



void Robot::takeDamage(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    int remainingDamage = amount;

    for (Status* status : statuses) {
        DamageAbsorbingStatus* absorbingStatus =
            dynamic_cast<DamageAbsorbingStatus*>(status);

        if (absorbingStatus == nullptr) {
            continue;
        }

        remainingDamage = absorbingStatus->absorbDamage(remainingDamage);

        if (remainingDamage <= 0) {
            break;
        }
    }

    changeHealth(-remainingDamage);
    removeExpiredStatuses();
}



void Robot::dealDamage(Robot& other, int amount) {
    if (amount <= 0 || !other.isAlive()) {
        return;
    }

    bool wasAlive = other.isAlive();

    other.takeDamage(amount);

    if (wasAlive && !other.isAlive() && isEnemy != other.isEnemy) {
        addExperience(GameConstants::EXPERIENCE_FOR_KILL);
    }
}


int Robot::getEnergy() const {
    return energy;
}


int Robot::getMaxEnergy() const {
    return maxEnergy;
}


void Robot::changeEnergy(int amount) {
    energy = std::clamp(energy + amount, 0, maxEnergy);
}




bool Robot::spendEnergy(int amount) {
    if (amount < 0 || energy < amount) {
        return false;
    }

    energy -= amount;
    return true;
}



void Robot::recoverEnergy() {
    changeEnergy(GameConstants::ENERGY_RECOVERY);
}


int Robot::getRank() const {
    return rank;
}


int Robot::getExperience() const {
    return experience;
}

int Robot::getExperienceToRankUp() const {
    return experienceToRankUp;
}

int Robot::getAttack() const {
    return attack + temporaryAttackBonus;
}


void Robot::addExperience(int amount) {
    if (amount <= 0) {
        return;
    }

    experience += amount;

    while (experience >= experienceToRankUp) {
        experience -= experienceToRankUp;
        rankUp();
    }
}


void Robot::rankUp() {
    rank++;

    maxHealth += GameConstants::RANK_HEALTH_INCREASE;
    attack += GameConstants::RANK_ATTACK_INCREASE;
    maxEnergy += GameConstants::RANK_ENERGY_INCREASE;
    experienceToRankUp += GameConstants::RANK_EXPERIENCE_THRESHOLD_INCREASE;

    if (!isEnemy) {
        pendingRankChoices++;
    }
}


void Robot::interact(Robot& other) {
    if (!other.isAlive()) {
        return;
    }

    if (isEnemy != other.isEnemy) {
        dealDamage(other, getAttack());
    }
    else {
        other.changeHealth(GameConstants::HEAL_AMOUNT);
    }
}


int Robot::getX() const {
    return position.getX();
}


int Robot::getY() const {
    return position.getY();
}


void Robot::setPosition(int xValue, int yValue) {
    position.setPosition(xValue, yValue);
}


bool Robot::isAlive() const {
    return health > 0;
}


bool Robot::getIsEnemy() const {
    return isEnemy;
}


int Robot::getSpeed() const {
    return speed;
}


int Robot::getMovementPoints() const {
    return movementPoints;
}


void Robot::startTurn() {
    movementPoints = speed;
}


bool Robot::spendMovement(int amount) {
    if (amount > movementPoints || amount < 0) {
        return false;
    }

    movementPoints -= amount;
    return true;
}


bool Robot::canMove() const {
    for (Status* status : statuses) {
        MovementBlockingStatus* blockingStatus =
            dynamic_cast<MovementBlockingStatus*>(status);

        if (blockingStatus != nullptr &&
            !status->isExpired() &&
            blockingStatus->blocksMovement()) {
            return false;
        }
    }

    return true;
}



int Robot::getVisibilityRange() const {
    return visibilityRange;
}






bool Robot::addAbility(AbilityType type) {
    if (hasAbility(type)) {
        return false;
    }

    if (type == AbilityType::AreaAttack) {
        abilities.push_back(new AreaAttack());
    }
    else if (type == AbilityType::RangedAttack) {
        abilities.push_back(new RangedAttack());
    }
    else if (type == AbilityType::Heal) {
        abilities.push_back(new HealAbility());
    }
    else if (type == AbilityType::Teleport) {
        abilities.push_back(new TeleportAbility());
    }
    else {
        return false;
    }

    return true;
}


bool Robot::hasAbility(AbilityType type) const {
    for (Ability* ability : abilities) {
        if (ability->getType() == type) {
            return true;
        }
    }

    return false;
}


int Robot::getAbilityCount() const {
    return static_cast<int>(abilities.size());
}


const char* Robot::getAbilityName(int index) const {
    if (index < 0 || index >= getAbilityCount()) {
        return "Unknown";
    }

    return abilities[index]->getName();
}


int Robot::getAbilityEnergyCost(int index) const {
    if (index < 0 || index >= getAbilityCount()) {
        return 0;
    }

    return abilities[index]->getEnergyCost();
}


AbilityType Robot::getAbilityType(int index) const {
    if (index < 0 || index >= getAbilityCount()) {
        return AbilityType::AreaAttack;
    }

    return abilities[index]->getType();
}


bool Robot::handleAbilityBlock() {
    bool blocked = false;

    for (Status* status : statuses) {
        AbilityBlockingStatus* blockingStatus =
            dynamic_cast<AbilityBlockingStatus*>(status);

        if (blockingStatus != nullptr &&
            blockingStatus->blockAbilityAttempt()) {
            blocked = true;
        }
    }

    if (blocked) {
        removeExpiredStatuses();
    }

    return blocked;
}


bool Robot::useSelfAbility(int index) {
    if (index < 0 || index >= getAbilityCount()) {
        return false;
    }

    SelfAbility* ability = dynamic_cast<SelfAbility*>(abilities[index]);

    if (ability == nullptr || handleAbilityBlock()) {
        return false;
    }

    return ability->use(*this);
}


bool Robot::useAreaAbility(
    int index,
    const std::vector<Robot*>& robots
) {
    if (index < 0 || index >= getAbilityCount()) {
        return false;
    }

    AreaAbility* ability = dynamic_cast<AreaAbility*>(abilities[index]);

    if (ability == nullptr || handleAbilityBlock()) {
        return false;
    }

    return ability->use(*this, robots);
}


bool Robot::useRobotTargetAbility(int index, Robot& target) {
    if (index < 0 || index >= getAbilityCount()) {
        return false;
    }

    RobotTargetAbility* ability =
        dynamic_cast<RobotTargetAbility*>(abilities[index]);

    if (ability == nullptr || handleAbilityBlock()) {
        return false;
    }

    return ability->use(*this, target);
}


bool Robot::useCellTargetAbility(
    int index,
    GameField& field,
    int targetX,
    int targetY
) {
    if (index < 0 || index >= getAbilityCount()) {
        return false;
    }

    CellTargetAbility* ability =
        dynamic_cast<CellTargetAbility*>(abilities[index]);

    if (ability == nullptr || handleAbilityBlock()) {
        return false;
    }

    return ability->use(*this, field, targetX, targetY);
}


bool Robot::upgradeAbility(int index) {
    if (index < 0 || index >= getAbilityCount()) {
        return false;
    }

    abilities[index]->upgrade();
    return true;
}

int Robot::getAbilityUpgradeLevel(int index) const {
    if (index < 0 || index >= getAbilityCount()) {
        return -1;
    }
    return abilities[index]->getUpgradeLevel();
}





int Robot::getPendingRankChoices() const {
    return pendingRankChoices;
}


void Robot::completeRankChoice() {
    if (pendingRankChoices > 0) {
        pendingRankChoices--;
    }
}




Status* Robot::createStatus(StatusType type, int value) {
    if (type == StatusType::Slow) {
        int turns =
            value > 0
            ? value
            : GameConstants::SLOW_DEFAULT_TURNS;

        return new SlowStatus(turns);
    }

    if (type == StatusType::Overload) {
        return new OverloadStatus();
    }

    if (type == StatusType::Burning) {
        int turns =
            value > 0
            ? value
            : GameConstants::BURNING_DEFAULT_TURNS;

        return new BurningStatus(turns);
    }

    if (type == StatusType::Shield) {
        int amount =
            value > 0
            ? value
            : GameConstants::SHIELD_DEFAULT_AMOUNT;

        return new ShieldStatus(amount);
    }

    if (type == StatusType::HealthItem) {
        return new ItemReceivingStatus(
            type,
            ItemType::Health
        );
    }

    if (type == StatusType::EnergyItem) {
        return new ItemReceivingStatus(
            type,
            ItemType::Energy
        );
    }

    return new ItemReceivingStatus(
        StatusType::AttackItem,
        ItemType::Attack
    );
}


void Robot::addStatus(StatusType type, int value) {
    Status* newStatus = createStatus(type, value);

    bool itemStatus =
        type == StatusType::HealthItem ||
        type == StatusType::EnergyItem ||
        type == StatusType::AttackItem;

    if (!itemStatus) {
        for (Status* status : statuses) {
            if (status->getType() != type) {
                continue;
            }

            StackableStatus* stackableStatus =
                dynamic_cast<StackableStatus*>(status);

            if (stackableStatus != nullptr) {
                stackableStatus->merge(newStatus->getValue());
            }

            delete newStatus;
            return;
        }
    }

    AppliedStatus* appliedStatus = dynamic_cast<AppliedStatus*>(newStatus);

    if (appliedStatus != nullptr) {
        appliedStatus->onApplied(*this);
    }

    if (!newStatus->isExpired()) {
        statuses.push_back(newStatus);
    }
    else {
        delete newStatus;
    }
}


bool Robot::hasStatus(StatusType type) const {
    for (Status* status : statuses) {
        if (status->getType() == type &&
            !status->isExpired()) {
            return true;
        }
    }

    return false;
}


int Robot::getStatusValue(StatusType type) const {
    for (Status* status : statuses) {
        if (status->getType() == type &&
            !status->isExpired()) {
            return status->getValue();
        }
    }

    return 0;
}


void Robot::removeExpiredStatuses() {
    for (std::vector<Status*>::iterator it = statuses.begin();
        it != statuses.end();) {

        if ((*it)->isExpired()) {
            delete *it;
            it = statuses.erase(it);
        }
        else {
            ++it;
        }
    }
}


void Robot::processEndTurnEffects() {
    for (Status* status : statuses) {
        SimpleTurnEndStatus* simpleStatus =
            dynamic_cast<SimpleTurnEndStatus*>(status);

        if (simpleStatus != nullptr) {
            simpleStatus->onTurnEnd();
        }

        RobotTurnEndStatus* robotStatus =
            dynamic_cast<RobotTurnEndStatus*>(status);

        if (robotStatus != nullptr) {
            robotStatus->onTurnEnd(*this);
        }
    }

    removeExpiredStatuses();

    if (temporaryAttackTurns > 0) {
        temporaryAttackTurns--;

        if (temporaryAttackTurns == 0) {
            temporaryAttackBonus = 0;
        }
    }
}

void Robot::clearStatuses() {
    clearStatusesInternal();
}






bool Robot::hasInventory() const {
    return inventory != nullptr;
}


void Robot::addItem(ItemType type) {
    if (inventory != nullptr) {
        inventory->addItem(type);
    }
}


bool Robot::useItem(ItemType type) {
    if (inventory == nullptr) {
        return false;
    }

    return inventory->useItem(type, *this);
}


int Robot::getItemCount(ItemType type) const {
    if (inventory == nullptr) {
        return 0;
    }

    return inventory->getCount(type);
}


void Robot::applyTemporaryAttackBoost(int amount, int turns) {
    if (amount <= 0 || turns <= 0) {
        return;
    }

    temporaryAttackBonus += amount;
    temporaryAttackTurns =
        std::max(temporaryAttackTurns, turns);
}

void Robot::prepareForNextLevel(bool keepStatuses) {
    energy = maxEnergy;
    movementPoints = speed;
    temporaryAttackBonus = 0;
    temporaryAttackTurns = 0;

    if (!keepStatuses) {
        clearStatusesInternal();
    }
}

void Robot::raiseToRank(int targetRank) {
    while (rank < targetRank) {
        rankUp();
    }

    health = maxHealth;
    energy = maxEnergy;
    movementPoints = speed;
}

GameSaveData::RobotData Robot::createSaveData() const {
    GameSaveData::RobotData data{};
    data.enemy = isEnemy;
    data.x = getX();
    data.y = getY();
    data.health = health;
    data.maxHealth = maxHealth;
    data.attack = attack;
    data.energy = energy;
    data.maxEnergy = maxEnergy;
    data.speed = speed;
    data.movementPoints = movementPoints;
    data.experience = experience;
    data.experienceToRankUp = experienceToRankUp;
    data.rank = rank;
    data.visibilityRange = visibilityRange;
    data.pendingRankChoices = pendingRankChoices;
    data.temporaryAttackBonus = temporaryAttackBonus;
    data.temporaryAttackTurns = temporaryAttackTurns;

    data.healthItems = getItemCount(ItemType::Health);
    data.energyItems = getItemCount(ItemType::Energy);
    data.attackItems = getItemCount(ItemType::Attack);

    for (Ability* ability : abilities) {
        data.abilities.push_back({ability->getType(), ability->getUpgradeLevel()});
    }

    for (Status* status : statuses) {
        if (!status->isExpired()) {
            data.statuses.push_back({status->getType(), status->getValue()});
        }
    }

    return data;
}

bool Robot::restoreFromSaveData(const GameSaveData::RobotData& data) {
    if (data.enemy != isEnemy ||
        data.maxHealth <= 0 || data.health < 0 || data.health > data.maxHealth ||
        data.attack < 0 || data.maxEnergy <= 0 || data.energy < 0 ||
        data.energy > data.maxEnergy || data.speed < 0 ||
        data.movementPoints < 0 || data.movementPoints > data.speed ||
        data.experience < 0 || data.experienceToRankUp <= 0 || data.rank < 1 ||
        data.visibilityRange < 0 || data.pendingRankChoices < 0 ||
        data.temporaryAttackBonus < 0 || data.temporaryAttackTurns < 0) {
        return false;
    }

    clearAbilities();
    clearStatusesInternal();

    health = data.health;
    maxHealth = data.maxHealth;
    attack = data.attack;
    energy = data.energy;
    maxEnergy = data.maxEnergy;
    speed = data.speed;
    movementPoints = data.movementPoints;
    experience = data.experience;
    experienceToRankUp = data.experienceToRankUp;
    rank = data.rank;
    position.setPosition(data.x, data.y);
    visibilityRange = data.visibilityRange;
    pendingRankChoices = data.pendingRankChoices;
    temporaryAttackBonus = data.temporaryAttackBonus;
    temporaryAttackTurns = data.temporaryAttackTurns;

    if (!isEnemy) {
        if (inventory == nullptr) {
            inventory = new Inventory();
        }
        if (!inventory->setCounts(
                data.healthItems,
                data.energyItems,
                data.attackItems)) {
            return false;
        }
    }
    else if (data.healthItems != 0 || data.energyItems != 0 || data.attackItems != 0) {
        return false;
    }

    for (const GameSaveData::AbilityData& abilityData : data.abilities) {
        if (!addAbility(abilityData.type)) {
            return false;
        }
        int index = getAbilityCount() - 1;
        for (int level = 0; level < abilityData.upgradeLevel; ++level) {
            if (!upgradeAbility(index)) {
                return false;
            }
        }
    }

    for (const GameSaveData::StatusData& statusData : data.statuses) {
        if (statusData.type == StatusType::HealthItem ||
            statusData.type == StatusType::EnergyItem ||
            statusData.type == StatusType::AttackItem ||
            statusData.value <= 0) {
            return false;
        }
        addStatus(statusData.type, statusData.value);
    }

    return true;
}
