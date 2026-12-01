#pragma once
#include "GameField.h"
#include "Base.h"
#include "UnitFactory.h"
#include "ConsoleUtils.h"
#include "BuildingFactory.h"
#include <sstream>

class GameMediator {
private:
    GameField& field;
    Base& myBase;
    Base& enemyBase;
    YourArmyFactory& myFactory;
    EnemiesFactory& enemyFactory;

    int fieldStartY = 6;
    int outputY = 0;

    bool isBlueTurn = true;
    int selectedUnitId = -1;
    bool hasSelected = false;

public:
    GameMediator(GameField& f, Base& mb, Base& eb, YourArmyFactory& mf, EnemiesFactory& ef)
        : field(f), myBase(mb), enemyBase(eb), myFactory(mf), enemyFactory(ef) {
    }

    bool getIsBlueTurn() const { return isBlueTurn; }
    bool getHasSelected() const { return hasSelected; }
    int getSelectedUnitId() const { return selectedUnitId; }

    void setFieldStartY(int y) { fieldStartY = y; }
    void setOutputY(int y) { outputY = y; }

    void endTurn() {
        myBase.tickResearches();
        enemyBase.tickResearches();

        isBlueTurn = !isBlueTurn;
        selectedUnitId = -1;
        hasSelected = false;
    }

    void createUnit(int baseColor, int type, int x, int y) {
        Base& targetBase = (baseColor == 9) ? myBase : enemyBase;
        const ArmyFactory& factory = (baseColor == 9) ? static_cast<const ArmyFactory&>(myFactory) : static_cast<const ArmyFactory&>(enemyFactory);

        if (x < 0 || x >= field.getWidth() || y < 0 || y >= field.getHeight()) {
            std::cout << "Ошибка: координаты (" << x << "," << y << ") вне поля!\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Attempted to create unit at invalid coordinates (" + std::to_string(x) + "," + std::to_string(y) + ")"));
            return;
        }
        if (field.getUnitAt(x, y) != nullptr) {
            std::cout << "Ошибка: клетка (" << x << "," << y << ") уже занята!\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Attempted to create unit on occupied cell (" + std::to_string(x) + "," + std::to_string(y) + ")"));
            return;
        }

        auto unit = targetBase.createUnit(factory, type);
        if (unit) {
            try {
                field.addUnit(std::move(unit), x, y);
                std::cout << "Юнит создан и размещён на (" << x << "," << y << ")\n";

                drawCell(field, x, y, fieldStartY);
                drawBases(myBase, enemyBase);
                endTurn();
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка размещения: " << e.what() << "\n";
                Logger::getInstance().log(LogEvent("WARNING", "BASE",
                    "Failed to place unit at (" + std::to_string(x) + "," + std::to_string(y) + "): " + e.what()));
                targetBase.removeUnitCount();
            }
        }
    }

    void selectUnit(int id) {
        if (hasSelected) {
            std::cout << "Вы уже выбрали юнита в этом ходу. Походите им или завершите ход командой 'end'.\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Attempted to select unit ID " + std::to_string(id) + " when another unit is already selected"));
            return;
        }

        Unit* u = field.findUnitById(id);
        if (!u) {
            std::cout << "Юнит с ID " << id << " не найден.\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Attempted to select non-existent unit ID " + std::to_string(id)));
            return;
        }

        int playerColor = isBlueTurn ? 9 : 12;
        if (u->getColor() != playerColor) {
            std::cout << "Нельзя выбрать чужого юнита!\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Attempted to select enemy unit ID " + std::to_string(id)));
            return;
        }

        selectedUnitId = id;
        hasSelected = true;
        std::cout << "Выбран юнит [" << u->getName() << "] (ID " << id << ").\n";
        std::ostringstream msg;
        msg << *u << " selected for this turn";
        Logger::getInstance().log(LogEvent("INFO", "UNIT", msg.str()));
    }

    void moveUnit(int unitId, int x, int y) {
        if (!hasSelected || unitId != selectedUnitId) {
            std::cout << "Сначала выберите этого юнита командой 'select unit " << unitId << "'.\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Attempted to move unit ID " + std::to_string(unitId) + " without selecting it"));
            return;
        }

        Unit* u = field.findUnitById(unitId);
        if (!u) {
            std::cout << "Юнит с ID " << unitId << " не найден.\n";
            Logger::getInstance().log(LogEvent("WARNING", "UNIT",
                "Attempted to move non-existent unit ID " + std::to_string(unitId)));
            return;
        }

        int fx, fy;
        field.getUnitCoordinates(u, fx, fy);

        std::ostringstream who;
        who << *u;

        try {
            field.gameMoveUnit(fx, fy, x, y);
            std::cout << "Юнит перемещён.\n";

            std::ostringstream msg;
            msg << who.str() << " moved from (" << fx << "," << fy << ") to (" << x << "," << y << ")";
            Logger::getInstance().log(LogEvent("INFO", "UNIT", msg.str()));

            drawCell(field, fx, fy, fieldStartY);
            drawCell(field, x, y, fieldStartY);
            drawBases(myBase, enemyBase);

            Unit* uAfterMove = field.findUnitById(unitId);
            if (!uAfterMove) {
                endTurn();
                return;
            }

            if (field.hasBuilding(x, y)) {
                gotoxy(0, outputY);
                field.triggerBuildingEffect(x, y, *uAfterMove);
                drawCell(field, x, y, fieldStartY);
            }

            if (uAfterMove->getMovementPoints() <= 0) {
                uAfterMove->resetMovement();
                endTurn();
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка перемещения: " << e.what() << "\n";
            Logger::getInstance().log(LogEvent("WARNING", "UNIT",
                "Failed to move unit ID " + std::to_string(unitId) + " to (" + std::to_string(x) + "," + std::to_string(y) + "): " + e.what()));
        }
    }

    void attackUnit(int attackerId, int targetId) {
        if (!hasSelected || attackerId != selectedUnitId) {
            std::cout << "Сначала выберите атакующего командой 'select unit " << attackerId << "'.\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Attempted to attack with unit ID " + std::to_string(attackerId) + " without selecting it"));
            return;
        }

        Unit* attacker = field.findUnitById(attackerId);
        Unit* target = field.findUnitById(targetId);

        if (!attacker || !target) {
            std::cout << "Ошибка: один из юнитов не найден.\n";
            Logger::getInstance().log(LogEvent("WARNING", "COMBAT",
                "Attack failed: one of the units not found (attacker ID " + std::to_string(attackerId) + ", target ID " + std::to_string(targetId) + ")"));
            return;
        }

        if (attacker->getColor() == target->getColor()) {
            std::cout << "Ошибка: нельзя атаковать своих!\n";
            Logger::getInstance().log(LogEvent("WARNING", "COMBAT",
                "Attempted friendly fire: unit ID " + std::to_string(attackerId) + " attacked unit ID " + std::to_string(targetId)));
            return;
        }

        int ax, ay, tx, ty;
        field.getUnitCoordinates(attacker, ax, ay);
        field.getUnitCoordinates(target, tx, ty);
        int dist = std::abs(ax - tx) + std::abs(ay - ty);

        if (dist > attacker->getAttackRange()) {
            std::cout << "Ошибка: цель слишком далеко (дистанция " << dist
                << ", а дальность атаки " << attacker->getAttackRange() << ").\n";
            Logger::getInstance().log(LogEvent("WARNING", "COMBAT",
                "Attack failed: target ID " + std::to_string(targetId) + " is out of range (distance " + std::to_string(dist) + ", range " + std::to_string(attacker->getAttackRange()) + ")"));
            return;
        }

        int damage = attacker->getAttack();
        std::cout << "[" << attacker->getName() << "] атакует [" << target->getName()
            << "] на " << damage << " урона!\n";
        std::ostringstream act;
        act << *attacker << " attacks " << *target << ", damage " << damage;
        Logger::getInstance().log(LogEvent("INFO", "UNIT", act.str()));

        target->takeDamage(damage);

        if (target->getHealth() == 0) {
            std::cout << "Юнит [" << target->getName() << "] погиб!\n";
            if (target->getOwnerBase()) {
                target->getOwnerBase()->onUnitDeath(target);
            }
            field.removeDeadUnits();

            drawCell(field, tx, ty, fieldStartY);
            drawBases(myBase, enemyBase);
        }

        endTurn();
    }

    void build(const std::string& type, int x, int y) {
        int color = isBlueTurn ? 9 : 12;
        Base& base = (color == 9) ? myBase : enemyBase;

        auto newBuilding = BuildingFactory::createBuilding(type, color, x, y);
        if (!newBuilding) {
            std::cout << "Ошибка: неизвестный тип здания. Доступны: hospital, academy.\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Attempted to build unknown building type '" + type + "'"));
            return;
        }

        int cost = newBuilding->getCost();
        if (base.getResources() < cost) {
            std::cout << "Ошибка: недостаточно ресурсов! Нужно " << cost
                << ", а у вас " << base.getResources() << ".\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Not enough resources to build " + type + ". Required: " + std::to_string(cost) + ", available: " + std::to_string(base.getResources())));
            return;
        }

        try {
            field.placeBuilding(std::move(newBuilding), x, y);

            base.spendResources(cost);

            std::ostringstream msg;
            msg << base << " built " << type << " at (" << x << "," << y << ")";
            Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
            std::cout << "Построено здание: " << type << " на (" << x << "," << y << ").\n";
            std::cout << "Осталось ресурсов: " << base.getResources() << "\n";

            drawCell(field, x, y, fieldStartY);
            drawBases(myBase, enemyBase);
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка строительства: " << e.what() << "\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Failed to build " + type + " at (" + std::to_string(x) + "," + std::to_string(y) + "): " + e.what()));
        }
    }

    void research(const std::string& name) {
        int color = isBlueTurn ? 9 : 12;
        Base& base = (color == 9) ? myBase : enemyBase;

        int cost = 200;
        if (base.getResources() < cost) {
            std::cout << "Ошибка: недостаточно ресурсов! Нужно " << cost
                << ", а у вас " << base.getResources() << ".\n";
            Logger::getInstance().log(LogEvent("WARNING", "BASE",
                "Not enough resources to research " + name + ". Required: " + std::to_string(cost) + ", available: " + std::to_string(base.getResources())));
            return;
        }

        base.spendResources(cost);
        base.startResearch(name, 2);
        std::cout << "Исследование '" << name << "' начато. Осталось 2 хода.\n";
        std::cout << "Осталось ресурсов: " << base.getResources() << "\n";
        drawBases(myBase, enemyBase);
    }


    void printStats() {
        std::cout << "\n--- Юниты на поле ---\n";
        for (auto it = field.begin(); it != field.end(); ++it) {
            std::cout << "Клетка (" << it->x << "," << it->y << "): ";
            it->unit->printInfo();
            std::cout << "\n";
        }
        std::cout << "\n--- Здания на поле ---\n";
        int buildingCount = 0;
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                if (field.hasBuilding(x, y)) {
                    field.printBuildingInfo(x, y);
                    buildingCount++;
                }
            }
        }
        if (buildingCount == 0) std::cout << "Нет зданий.\n";
    }
};