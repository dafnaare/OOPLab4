#pragma once
#include <string>
#include <sstream>
#include "Unit.h"
#include "Logger.h"

class InteractionStrategy {
public:
    virtual ~InteractionStrategy() = default;
    virtual void apply(Unit& unit) = 0;
};

class AltarStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        std::string type = unit.getType();
        std::ostringstream who;
        who << unit;
        std::string unitInfo = who.str();

        if (type == "Infantry") {
            std::cout << "Алтарь даёт +5 к атаке (Пехота).\n";
            unit.addAttack(5);
            Logger::getInstance().log(LogEvent("INFO", "ENV",
                unitInfo + " received +5 attack from Altar"));
        }
        else if (type == "Archer") {
            std::cout << "Алтарь лечит на 20 HP (Лучник).\n";
            unit.heal(20);
            Logger::getInstance().log(LogEvent("INFO", "ENV",
                unitInfo + " received +20 HP from Altar"));
        }
        else if (type == "Cavalry") {
            std::cout << "Алтарь даёт +5 к броне (Конница).\n";
            unit.addArmor(5);
            Logger::getInstance().log(LogEvent("INFO", "ENV",
                unitInfo + " received +5 armor from Altar"));
        }
        else {
            std::cout << "Алтарь даёт +2 к атаке (Неизвестный тип).\n";
            unit.addAttack(2);
            Logger::getInstance().log(LogEvent("INFO", "ENV",
                unitInfo + " received +2 attack from Altar (unknown type)"));
        }
    }
};