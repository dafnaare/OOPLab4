#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include "Command.h"

class Handler {
protected:
    Handler* next = nullptr;
public:
    virtual ~Handler() = default;
    void setNext(Handler* n) { next = n; }
    virtual void handle(const std::string& cmd, GameMediator& mediator) = 0;
};

class CreateHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, typeStr, w3, coords;
        ss >> w1 >> w2 >> typeStr >> w3 >> coords;

        if (w1 == "create" && w2 == "unit") {
            try {
                size_t comma = coords.find(',');
                int x = std::stoi(coords.substr(0, comma));
                int y = std::stoi(coords.substr(comma + 1));

                int type = 0;
                if (typeStr == "swordsman") type = 1;
                else if (typeStr == "pikeman") type = 2;
                else if (typeStr == "lightarcher") type = 3;
                else if (typeStr == "heavyarcher") type = 4;
                else if (typeStr == "cataphract") type = 5;
                else if (typeStr == "rider") type = 6;

                int baseColor = mediator.getIsBlueTurn() ? 9 : 12;

                if (type > 0) {
                    CreateUnitCommand cmdObj(baseColor, type, x, y);
                    cmdObj.execute(mediator);
                }
                else {
                    std::cout << "Ошибка: неизвестный тип юнита. Введите help.\n";
                    Logger::getInstance().log(LogEvent("WARNING", "USER",
                        "Unknown unit type in command '" + cmd + "'"));
                }
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка в аргументах команды: " << e.what() << "\n";
                std::cout << "Используйте: create unit <type> at <x>,<y>\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "': " + e.what()));
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class SelectHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, idStr;
        if (!(ss >> w1 >> w2 >> idStr)) {
            if (w1 == "select") {
                std::cout << "Ошибка: используйте 'select unit <id>'.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "'"));
            }
            else if (next) next->handle(cmd, mediator);
            return;
        }

        if (w1 == "select" && w2 == "unit") {
            try {
                int id = std::stoi(idStr);
                SelectUnitCommand cmdObj(id);
                cmdObj.execute(mediator);
            }
            catch (...) {
                std::cout << "Ошибка: ID должен быть числом.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "'"));
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class MoveHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, idStr, w3, coords;
        ss >> w1 >> w2 >> idStr >> w3 >> coords;

        if (w1 == "move" && w2 == "unit") {
            try {
                int id = std::stoi(idStr);
                size_t comma = coords.find(',');
                if (comma == std::string::npos) throw std::invalid_argument("Нет запятой");

                int x = std::stoi(coords.substr(0, comma));
                int y = std::stoi(coords.substr(comma + 1));

                MoveUnitCommand cmdObj(id, x, y);
                cmdObj.execute(mediator);
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка в аргументах команды: " << e.what() << "\n";
                std::cout << "Используйте: move unit <id> to <x>,<y>\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "': " + e.what()));
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class AttackHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, w2, idStr, w3, targetStr;
        ss >> w1 >> w2 >> idStr >> w3 >> targetStr;

        if (w1 == "attack" && w2 == "unit") {
            try {
                int unitId = std::stoi(idStr);
                int targetId = std::stoi(targetStr);
                AttackCommand cmdObj(unitId, targetId);
                cmdObj.execute(mediator);
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка в аргументах команды: " << e.what() << "\n";
                std::cout << "Используйте: move unit <id> to <x>,<y>\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "'"));
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class BuildHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, typeStr, w2, coords;

        ss >> w1 >> typeStr >> w2 >> coords;

        if (w1 == "build") {
            if (typeStr != "hospital" && typeStr != "academy") {
                std::cout << "Ошибка: неизвестный тип здания. Доступны: hospital, academy.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Unknown building type in command '" + cmd + "'"));
                return;
            }
            try {
                size_t comma = coords.find(',');
                int x = std::stoi(coords.substr(0, comma));
                int y = std::stoi(coords.substr(comma + 1));

                BuildCommand cmdObj(typeStr, x, y);
                cmdObj.execute(mediator);
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка в аргументах команды: " << e.what() << "\n";
                std::cout << "Используйте: move unit <id> to <x>,<y>\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "': " + e.what()));
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class ResearchHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, name;
        if (!(ss >> w1 >> name)) {
            if (w1 == "research") {
                std::cout << "Ошибка: используйте 'research <name>'.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "'"));
            }
            else if (next) next->handle(cmd, mediator);
            return;
        }

        if (w1 == "research") {
            if (name != "attack_upgrade") {
                std::cout << "Ошибка: неизвестное исследование. Доступно: attack_upgrade.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Invalid arguments in command '" + cmd + "'"));
                return;
            }
            ResearchCommand cmdObj(name);
            cmdObj.execute(mediator);
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class StatsHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "stats") {
            StatsCommand c; c.execute(mediator);
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class EndTurnHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "end") {
            mediator.endTurn();
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class LogControlHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        std::stringstream ss(cmd);
        std::string w1, arg1, arg2;
        ss >> w1 >> arg1 >> arg2;

        if (w1 == "set_logger") {
            if (arg1 != "console" && arg1 != "file" && arg1 != "null") {
                std::cout << "Ошибка: неизвестный тип логгера. Доступны: console, file, null.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Unknown logger type in command '" + cmd + "'"));
            }
            else {
                if (arg1 == "file" && arg2.empty()) arg2 = "game_log.txt";
                Logger::getInstance().setLoggerFromString(arg1, arg2);
                std::cout << "Логгер изменён на: " << arg1 << "\n";
            }
        }
        else if (w1 == "set_format") {
            if (arg1 != "text" && arg1 != "json" && arg1 != "csv") {
                std::cout << "Ошибка: неизвестный формат. Доступны: text, json, csv.\n";
                Logger::getInstance().log(LogEvent("WARNING", "USER",
                    "Unknown format in command '" + cmd + "'"));
            }
            else {
                Logger::getInstance().setFormatterFromString(arg1);
                std::cout << "Формат изменён на: " << arg1 << "\n";
            }
        }
        else if (next) next->handle(cmd, mediator);
    }
};

class HelpHandler : public Handler {
public:
    void handle(const std::string& cmd, GameMediator& mediator) override {
        if (cmd == "help") {
            std::cout << "=== СПРАВКА ===\n";
            std::cout << "create unit <type> at <x>,<y>  (types: swordsman, pikeman, lightarcher, heavyarcher, cataphract, rider)\n";
            std::cout << "select unit <id>  (выбрать юнита для хода)\n";
            std::cout << "move unit <id> to <x>,<y>\n";
            std::cout << "attack unit <id> target <id>\n";
            std::cout << "build <type> at <x>,<y>  (types: hospital, academy)\n";
            std::cout << "research <name>  (доступно: attack_upgrade)\n";
            std::cout << "stats  (информация о юнитах)\n";
            std::cout << "end  (закончить ход)\n";
            std::cout << "help\n";
            std::cout << "\nЛоггер:\n";
            std::cout << "set_logger console  (переключить вывод логов в консоль)\n";
            std::cout << "set_logger null  (отключить логирование)\n";
            std::cout << "set_logger file <filename>  (писать логи в файл, пример filename: game_log.txt или C:\Logs\game_log.json, если файла нет - создастся)\n";
            std::cout << "Формат:\n";
            std::cout << "set_format text  (текстовый формат)\n";
            std::cout << "set_format json  (формат JSON)\n";
            std::cout << "set_format csv  (формат CSV)\n";
        }
        else if (next) {
            next->handle(cmd, mediator);
        }
        else {
            std::cout << "Неизвестная команда. Введите help.\n";
            Logger::getInstance().log(LogEvent("WARNING", "USER",
                "Unknown command '" + cmd + "'"));
        }
    }
};