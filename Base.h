#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "Color.h"
#include "Unit.h"
#include "UnitFactory.h"
#include "Logger.h"

class Base;
inline std::ostream& operator<<(std::ostream& os, const Base& base);

class Base {
private:
    int x, y;
    int teamColor;
    int health;
    int maxHealth;
    int maxUnits;
    int defenseLevel;
    int resources;
    int currentUnitsCount;

    int attackBonus = 0;

    struct Research {
        std::string name;
        int turnsLeft;
    };
    std::vector<Research> activeResearches;

public:
    Base(int startX, int startY, int color, int gameMaxUnits)
        : x(startX), y(startY), teamColor(color),
        health(1000), maxHealth(1000),
        maxUnits(gameMaxUnits/2), defenseLevel(10),
        resources(0), currentUnitsCount(0) {
    }

    int getX() const { return x; }
    int getY() const { return y; }
    int getColor() const { return teamColor; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getResources() const { return resources; }
    int getCurrentUnitsCount() const { return currentUnitsCount; }
    int getMaxUnits() const { return maxUnits; }

    int getAttackBonus() const { return attackBonus; }

    void startResearch(const std::string& name, int turns) {
        activeResearches.push_back({ name, turns });
        std::ostringstream msg;
        msg << *this << " started research '" << name << "' for " << turns << " turns";
        Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
    }

    void tickResearches() {
        for (auto it = activeResearches.begin(); it != activeResearches.end(); ) {
            it->turnsLeft--;
            if (it->turnsLeft <= 0) {
                if (it->name == "attack_upgrade") {
                    attackBonus += 5;
                    setColor(teamColor, 0);
                    std::cout << "База: исследование 'attack_upgrade' завершено! +5 к атаке будущих юнитов.\n";
                    setColor(7, 0);
                    std::ostringstream msg;
                    msg << *this << " research 'attack_upgrade' completed! +5 attack for future units.";
                    Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
                }
                it = activeResearches.erase(it);
            }
            else {
                setColor(teamColor, 0);
                std::cout << "База: исследование '" << it->name << "' в процессе, осталось " << it->turnsLeft << " ход(ов).\n";
                setColor(7, 0);
                ++it;
            }
        }
    }

    void printInfo() const {
        setColor(teamColor, 0);
        std::cout << "--- БАЗА (Команда " << (teamColor == 9 ? "Свои" : "Враги") << ") --- ";
        std::cout << "HP: " << health << "/" << maxHealth
            << " | Ресурсы: " << resources
            << " | Юниты: " << currentUnitsCount << "/" << maxUnits
            << " | Защита: " << defenseLevel << "\n";
        setColor(7, 0);
    }


    std::unique_ptr<Unit> createUnit(const ArmyFactory& factory, int type) {
        if (currentUnitsCount >= maxUnits) {
            std::cout << "Ошибка: Достигнут лимит юнитов для этой базы!\n";
            std::ostringstream msg;
            msg << *this << ": The unit limit for this base has been reached! The unit was not created! Unit limit: " << maxUnits;
            Logger::getInstance().log(LogEvent("WARNING", "BASE", msg.str()));
            return nullptr;
        }

        std::unique_ptr<Unit> newUnit = nullptr;

        switch (type) {
        case 1: newUnit = factory.createSwordsman(); break;
        case 2: newUnit = factory.createPikeman(); break;
        case 3: newUnit = factory.createLightArcher(); break;
        case 4: newUnit = factory.createHeavyArcher(); break;
        case 5: newUnit = factory.createCataphract(); break;
        case 6: newUnit = factory.createRider(); break;
        default:
            std::cout << "Ошибка: Неизвестный тип юнита!\n";
            return nullptr;
        }

        if (newUnit) {
            newUnit->addAttack(attackBonus);
            newUnit->setOwnerBase(this);
            currentUnitsCount++;
            setColor(teamColor, 0);
            std::cout << "Юнит [" << newUnit->getName() << "] создан базой и добавлен в учёт.\n";
            setColor(7, 0);
            std::ostringstream msg;
            msg << *this << " created " << *newUnit;
            Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
        }
        return newUnit;
    }

    void removeUnitCount() {
        if (currentUnitsCount > 0) {
            currentUnitsCount--;
        }
    }

    void addResources(int amount) {
        resources += amount;
        std::cout << "База получила " << amount << " ресурсов. Итого: " << resources << "\n";
        std::ostringstream msg;
        msg << *this << " received " << amount << " resources. Total: " << resources;
        Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
    }

    bool spendResources(int amount) {
        if (resources >= amount) {
            resources -= amount;
            return true;
        }
        return false;
    }


    void takeDamage(int incomingDamage) {
        int reduced = std::max(0, incomingDamage - defenseLevel);
        health = std::max(0, health - reduced);

        setColor(12, 0);
        std::cout << "База получила " << reduced << " урона! Осталось HP: " << health << "\n";
        setColor(7, 0);
        std::ostringstream msg;
        msg << *this << " took " << reduced << " damage. HP: " << health;
        Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));

        if (health == 0) {
            setColor(12, 0);
            std::cout << "!!! БАЗА УНИЧТОЖЕНА! Команда " << (teamColor == 9 ? "Свои" : "Враги") << " проиграла. !!!\n";
            setColor(7, 0);
            std::ostringstream msg;
            msg << *this << " DESTROYED!";
            Logger::getInstance().log(LogEvent("ALERT", "BASE", msg.str()));
        }
    }

    void onUnitDeath(Unit* deadUnit) {
        setColor(teamColor, 0);
        std::cout << "База " << (teamColor == 9 ? "СИНИХ" : "КРАСНЫХ") << " получила уведомление: юнит ["
            << deadUnit->getName() << "] погиб.\n";
        setColor(7, 0);
        std::ostringstream msg;
        msg << *this << " notified: " << *deadUnit << " died";
        Logger::getInstance().log(LogEvent("INFO", "BASE", msg.str()));
        if (currentUnitsCount > 0) {
            currentUnitsCount--;
        }
    }
};

inline std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << "Base (Color=" << (base.getColor() == 9 ? "BLUE" : "RED") << ", HP=" << base.getHealth() << ", Res=" << base.getResources() << ")";
    return os;
}