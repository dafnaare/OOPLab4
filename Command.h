#pragma once
#include "GameMediator.h"


class Command {
public:
    virtual ~Command() = default;
    virtual void execute(GameMediator& mediator) = 0;
};

class CreateUnitCommand : public Command {
    int baseColor, type, x, y;
public:
    CreateUnitCommand(int bc, int t, int x, int y) : baseColor(bc), type(t), x(x), y(y) {}
    void execute(GameMediator& mediator) override { mediator.createUnit(baseColor, type, x, y); }
};

class SelectUnitCommand : public Command {
    int id;
public:
    SelectUnitCommand(int id) : id(id) {}
    void execute(GameMediator& mediator) override { mediator.selectUnit(id); }
};

class MoveUnitCommand : public Command {
    int id, x, y;
public:
    MoveUnitCommand(int id, int x, int y) : id(id), x(x), y(y) {}
    void execute(GameMediator& mediator) override { mediator.moveUnit(id, x, y); }
};

class AttackCommand : public Command {
    int attackerId, targetId;
public:
    AttackCommand(int a, int t) : attackerId(a), targetId(t) {}
    void execute(GameMediator& mediator) override {
        mediator.attackUnit(attackerId, targetId);
    }
};

class BuildCommand : public Command {
private:
    std::string buildingType;
    int x, y;

public:
    BuildCommand(const std::string& type, int x, int y)
        : buildingType(type), x(x), y(y) {
    }
    void execute(GameMediator& mediator) override {
        mediator.build(buildingType, x, y);
    }
};

class ResearchCommand : public Command {
    std::string researchName;
public:
    ResearchCommand(const std::string& name) : researchName(name) {}
    void execute(GameMediator& mediator) override {
        mediator.research(researchName);
    }
};

class StatsCommand : public Command {
public:
    void execute(GameMediator& mediator) override { mediator.printStats(); }
};