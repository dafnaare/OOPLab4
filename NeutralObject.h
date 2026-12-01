#pragma once
#include "Unit.h"
#include "Strategy.h"
#include "Logger.h"
#include <sstream>

class NeutralObject {
public:
    virtual ~NeutralObject() = default;
    virtual char getSymbol() const = 0;
    virtual int getColor() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string toString() const = 0;
    virtual void interact(Unit& unit, int defenseBonus) = 0;
};

inline std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << obj.toString();
    return os;
}

class Chest : public NeutralObject {
public:
    char getSymbol() const override { return '$'; }
    int getColor() const override { return 14; }
    std::string getName() const override { return "Сундук"; }
    std::string toString() const override { return "Chest"; }
    void interact(Unit& unit, int defenseBonus) override {
        setColor(getColor(), 0);
        std::cout << "Сундук открыт! Получено 100 ресурсов.\n";
        setColor(7, 0);
        std::ostringstream msg;
        msg << unit << " opened " << *this << ": +100 gold";
        Logger::getInstance().log(LogEvent("INFO", "ENV", msg.str()));
        if (unit.getOwnerBase() != nullptr) {
            unit.getOwnerBase()->addResources(100);
        }
    }
};

class Trap : public NeutralObject {
public:
    char getSymbol() const override { return '#'; }
    int getColor() const override { return 12; }
    std::string getName() const override { return "Ловушка"; }
    std::string toString() const override { return "Trap"; }
    void interact(Unit& unit, int defenseBonus) override {
        setColor(getColor(), 0);
        std::cout << "Ловушка! Юнит получает 20 урона.\n";
        setColor(7, 0);
        std::ostringstream msg;
        msg << unit << " stepped on " << *this << ": -20 HP";
        Logger::getInstance().log(LogEvent("INFO", "ENV", msg.str()));
        unit.takeDamage(20, defenseBonus);
    }
};

class Altar : public NeutralObject {
private:
    AltarStrategy strategy;

public:
    char getSymbol() const override { return (char)30; }
    int getColor() const override { return 13; }
    std::string getName() const override { return "Алтарь силы"; }
    std::string toString() const override { return "Altar"; }
    void interact(Unit& unit, int defenseBonus) override {
        setColor(getColor(), 0);
        std::cout << "Алтарь активирован! ";
        setColor(7, 0);
        std::ostringstream msg;
        msg << unit << " activated " << *this;
        Logger::getInstance().log(LogEvent("INFO", "ENV", msg.str()));
        strategy.apply(unit);
    }
};

class Spring : public NeutralObject {
public:
    char getSymbol() const override { return (char)31; }
    int getColor() const override { return 11; }
    std::string getName() const override { return "Источник жизни"; }
    std::string toString() const override { return "Spring"; }
    void interact(Unit& unit, int defenseBonus) override {
        setColor(getColor(), 0);
        std::cout << "Источник жизни! Юнит полностью восстановил здоровье.\n";
        setColor(7, 0);
        std::ostringstream msg;
        msg << unit << " used " << *this << ": full heal";
        Logger::getInstance().log(LogEvent("INFO", "ENV", msg.str()));
        unit.heal(9999);
    }
};
