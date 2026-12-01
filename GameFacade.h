#pragma once
#include "Handler.h"
#include "GameMediator.h"
#include "Logger.h"

class GameFacade {
private:
    GameMediator mediator;
    std::vector<std::unique_ptr<Handler>> handlers;
    Handler* firstHandler = nullptr;
    LoggingProxy& logger_ = Logger::getInstance();

public:
    GameFacade(GameField& f, Base& mb, Base& eb, YourArmyFactory& mf, EnemiesFactory& ef)
        : mediator(f, mb, eb, mf, ef)
    {
        handlers.push_back(std::make_unique<CreateHandler>());
        handlers.push_back(std::make_unique<SelectHandler>());
        handlers.push_back(std::make_unique<MoveHandler>());
        handlers.push_back(std::make_unique<AttackHandler>());
        handlers.push_back(std::make_unique<BuildHandler>());
        handlers.push_back(std::make_unique<ResearchHandler>());
        handlers.push_back(std::make_unique<StatsHandler>());
        handlers.push_back(std::make_unique<EndTurnHandler>());
        handlers.push_back(std::make_unique<LogControlHandler>());
        handlers.push_back(std::make_unique<HelpHandler>());

        for (size_t i = 0; i + 1 < handlers.size(); ++i)
            handlers[i]->setNext(handlers[i + 1].get());
        firstHandler = handlers.front().get();
    }

    void createUnit(int baseColor, int type, int x, int y) { mediator.createUnit(baseColor, type, x, y); }
    void moveUnit(int id, int x, int y) { mediator.moveUnit(id, x, y); }
    void attack(int attackerId, int targetId) { mediator.attackUnit(attackerId, targetId); }
    void buildBuilding(const std::string& type, int x, int y) { mediator.build(type, x, y); }
    void getStats() { mediator.printStats(); }

    bool getIsBlueTurn() const {
        return mediator.getIsBlueTurn();
    }
    bool getHasSelected() const {
        return mediator.getHasSelected();
    }
    int getSelectedUnitId() const {
        return mediator.getSelectedUnitId();
    }

    void setFieldStartY(int y) {
        mediator.setFieldStartY(y);
    }
    void setOutputY(int y) {
        mediator.setOutputY(y);
    }

    void processInput(const std::string& input) {
        logger_.log(LogEvent("INFO", "USER", input));
        if (firstHandler) {
            firstHandler->handle(input, mediator);
        }
    }
};