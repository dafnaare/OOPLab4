#pragma once
#include <iostream>
#include <string>
#include "Unit.h"

class Building {
protected:
    int teamColor = 7;
    int x, y;

public:
    Building(int color, int startX, int startY)
        : teamColor(color), x(startX), y(startY) {
    }

    virtual ~Building() = default;

    int getColor() const { return teamColor; }
    int getX() const { return x; }
    int getY() const { return y; }

    virtual void onUnitEnter(Unit& unit) = 0;
    virtual std::string getName() const = 0;
    virtual int getCost() const = 0;
    virtual char getSymbol() const = 0;
};

class Hospital : public Building {
public:
    Hospital(int color, int x, int y) : Building(color, x, y) {}

    void onUnitEnter(Unit& unit) override {
        if (unit.getColor() == teamColor) {
            unit.heal(50);
            setColor(teamColor, 0);
            std::cout << "Больница восстановила 50 HP юниту " << unit.getName() << "\n";
            setColor(7, 0);
        }
    }
    std::string getName() const override { return "Больница"; }
    int getCost() const override { return 100; }
    char getSymbol() const override { return (char)3; }
};

class Academy : public Building {
public:
    Academy(int color, int x, int y) : Building(color, x, y) {}

    void onUnitEnter(Unit& unit) override {
        if (unit.getColor() == teamColor) {
            unit.addAttack(5);
            setColor(teamColor, 0);
            std::cout << "Академия дала +5 к атаке юниту " << unit.getName() << "\n";
            setColor(7, 0);
        }
    }
    std::string getName() const override { return "Академия"; }
    int getCost() const override { return 150; }
    char getSymbol() const override { return 'A'; }
};
