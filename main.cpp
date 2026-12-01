#include <iostream>
#include <limits>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>

#include "Color.h"
#include "ConsoleUtils.h" 
#include "Unit.h"
#include "GameField.h"
#include "UnitFactory.h"
#include "Base.h"
#include "NeutralObject.h"
#include "GameFacade.h"

int getIntInput() {
    int value;
    while (!((std::cin >> value) && (value >= 0))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка ввода. Введите неотрицательное целое число: ";
    }
    return value;
}

int inputXY(int maxCoord) {
    int coord = getIntInput();
    while (!(coord >= 0 && coord <= maxCoord)) {
        std::cout << "Ошибка ввода. Введите координату от 0 до " << maxCoord << ": ";
        coord = getIntInput();
    }
    return coord;
}

void updateField(GameField& field) {
    system("cls");
    std::cout << "========================================\n";
    std::cout << "           ТЕКУЩЕЕ ПОЛЕ\n";
    std::cout << "========================================\n";
    field.print();
}

void runDemoScenarios() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    GameField field(8, 8, 20);
    YourArmyFactory myFactory;
    EnemiesFactory enemyFactory;
    Base myBase(0, 7, 9, 10);
    Base enemyBase(7, 0, 12, 10);
    field.placeBase(&myBase, myBase.getX(), myBase.getY());
    field.placeBase(&enemyBase, enemyBase.getX(), enemyBase.getY());

    GameFacade facade(field, myBase, enemyBase, myFactory, enemyFactory);

    const int fieldStartY = 6;
    const int commandY = fieldStartY + field.getHeight() + 1;
    const int outputY = commandY + 1;
    facade.setFieldStartY(fieldStartY);
    facade.setOutputY(outputY);

    Logger::getInstance().setLoggerFromString("console");
    Logger::getInstance().setFormatterFromString("text");

    system("cls");
    std::cout << "=== Демонстрация системы логирования (работа 4) ===\n\n";
    std::cout << "Поле 8x8. Каждой базе выдаётся стартовый капитал 500:\n\n";
    myBase.addResources(500);
    enemyBase.addResources(500);
    std::cout << "\nНажмите Enter, чтобы начать...";
    std::cin.get();

    std::string scenario;

    auto screen = [&](const std::string& description) {
        system("cls");
        gotoxy(0, 0); std::cout << "=== " << scenario << " ===";
        gotoxy(0, 1); myBase.printInfo();
        gotoxy(0, 2); enemyBase.printInfo();
        gotoxy(0, 4); std::cout << description;
        gotoxy(0, fieldStartY); field.print();
        };

    auto step = [&](const std::string& cmd, const std::string& description) {
        screen(description);
        gotoxy(0, commandY);
        std::cout << (facade.getIsBlueTurn() ? "[Синие]" : "[Красные]") << " > " << cmd << "\n";
        facade.processInput(cmd);
        int promptY = std::max(outputY + 6, getConsoleHeight() - 1);
        gotoxy(0, promptY);
        std::cout << "Нажмите Enter для продолжения...";
        std::cin.get();
        };

    auto idAt = [&](int x, int y) -> std::string {
        Unit* u = field.getUnitAt(x, y);
        return u ? std::to_string(u->getId()) : "0";
        };

    scenario = "Сценарий 1: логирование в консоль, текстовый формат";
    step("set_logger console", "Включаем вывод лога в консоль");
    step("set_format text", "Включаем текстовый формат");
    step("create unit heavyarcher at 1,6", "Синие создают тяжёлого лучника (USER, BASE)");
    step("create unit swordsman at 2,5", "Красные создают мечника (USER, BASE)");
    const std::string archer = idAt(1, 6);
    const std::string swordsman = idAt(2, 5);
    step("select unit " + archer, "Синие выбирают лучника (USER, UNIT)");
    step("attack unit " + archer + " target " + swordsman, "Лучник стреляет в мечника (USER, UNIT, COMBAT)");

    scenario = "Сценарий 2: логирование в файл, формат JSON";
    step("set_logger file game_log.json", "Переключаем лог в файл game_log.json");
    step("set_format json", "Формат JSON. Дальше логи идут в файл, в консоли их нет");
    step("build hospital at 6,1", "Красные строят госпиталь (USER, BASE -> в файл)");
    step("research attack_upgrade", "Красные начинают исследование (USER, BASE -> в файл)");

    scenario = "Сценарий 3: отключение и повторное включение логирования";
    step("set_logger null", "Отключаем лог. Файловый логгер уничтожается и закрывает файл (RAII)");

    system("cls");
    std::cout << "=== Последние записи в game_log.json ===\n\n";
    {
        std::ifstream in("game_log.json");
        if (!in) {
            std::cout << "Не удалось открыть game_log.json\n";
        }
        else {
            std::vector<std::string> lines;
            std::string line;
            while (std::getline(in, line)) lines.push_back(line);
            size_t from = lines.size() > 8 ? lines.size() - 8 : 0;
            for (size_t i = from; i < lines.size(); ++i) std::cout << lines[i] << "\n";
        }
    }
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.get();

    step("create unit swordsman at 6,2", "Красные создают мечника: юнит появился, но в логе пусто");
    step("set_logger console", "Включаем лог обратно в консоль");
    step("stats", "Команда stats снова попадает в лог (USER)");

    scenario = "Сценарий 4: переключение форматов на лету";
    field.placeObject(std::make_unique<Chest>(), 1, 5);
    step("set_format csv", "Формат CSV. На клетке (1,5) лежит сундук");
    step("select unit " + archer, "Синие выбирают лучника (CSV)");
    step("move unit " + archer + " to 1,5", "Лучник открывает сундук (USER, ENV, BASE, UNIT в CSV)");
    if (facade.getIsBlueTurn())
        step("end", "Синие завершают ход; у красных завершается исследование (BASE в CSV)");
    step("set_format text", "Возвращаем текстовый формат");
    step("select unit " + swordsman, "Красные выбирают мечника: запись уже в текстовом формате");
    step("end", "Красные завершают ход");

    Logger::getInstance().setLoggerFromString("console");
    Logger::getInstance().setFormatterFromString("text");

    system("cls");
    std::cout << "=== Демонстрация завершена ===\n";
    std::cout << "Показаны все 5 категорий: USER, UNIT, BASE, COMBAT, ENV;\n";
    std::cout << "три формата (text, json, csv) и три логгера (console, file, null).\n";
    std::cout << "Логгер возвращён в консоль, формат — текст.\n\n";
    std::cout << "Нажмите Enter для возврата в меню...";
    std::cin.get();
}


void playGame(GameField& field, YourArmyFactory& myFactory, EnemiesFactory& enemyFactory, Base& myBase, Base& enemyBase) {
    GameFacade facade(field, myBase, enemyBase, myFactory, enemyFactory);

    int fieldStartY = 6;
    int inputY = 0;

    drawGameHeader(myBase, enemyBase, fieldStartY, inputY, field.getHeight());
    drawFullField(field, fieldStartY);

    int outputY = inputY + 2;

    facade.setFieldStartY(fieldStartY);
    facade.setOutputY(outputY);

    std::string input;
    while (true) {
        gotoxy(0, inputY);
        std::cout << "                                                                                ";
        gotoxy(0, inputY);

        if (facade.getIsBlueTurn()) {
            setColor(9, 0);
            std::cout << "[СИНИЕ]";
        }
        else {
            setColor(12, 0);
            std::cout << "[КРАСНЫЕ]";
        }
        if (facade.getHasSelected()) {
            std::cout << " (юнит " << facade.getSelectedUnitId() << ")";
        }
        std::cout << " >> ";
        setColor(7, 0);

        std::getline(std::cin, input);
        scrollToTop();

        if (input == "exit") break;
        if (input.empty()) continue;

        clearOutputArea(outputY, 40);
        gotoxy(0, outputY);

        facade.processInput(input);

        gotoxy(0, inputY);
    }
}


void gameLoop(GameField& field, YourArmyFactory& myFactory, EnemiesFactory& enemyFactory) {
    int choice = 0;

    std::unique_ptr<Base> myBase = std::make_unique<Base>(0, field.getHeight() - 1, 9, field.getMaxUnits());
    std::unique_ptr<Base> enemyBase = std::make_unique<Base>(field.getWidth() - 1, 0, 12, field.getMaxUnits());

    field.placeBase(myBase.get(), myBase->getX(), myBase->getY());
    field.placeBase(enemyBase.get(), enemyBase->getX(), enemyBase->getY());

    while (choice != 10) {
        updateField(field);

        std::cout << "\n========================================\n";
        std::cout << "           ЧТО ХОТИТЕ СДЕЛАТЬ?\n";
        std::cout << "========================================\n";
        std::cout << "1. Добавить своего юнита (синий)\n";
        std::cout << "2. Добавить врага (красный)\n";
        std::cout << "3. Переместить юнита (вручную)\n";
        std::cout << "4. Удалить юнита\n";
        std::cout << "5. Показать подробную информацию обо всех юнитах\n";
        std::cout << "6. Скопировать поле (Демонстрация глубокого копирования)\n";
        std::cout << "7. Запустить сценарии использования\n";
        std::cout << "8. Добавить нейтральные объекты на поле\n";
        std::cout << "9. Начать игру (командный режим)\n";
        std::cout << "10. Выход\n";
        std::cout << "Выберите действие: ";

        choice = getIntInput();

        switch (choice) {
        case 1:
        case 2: {
            int type, x, y;
            std::cout << "\nВыберите тип юнита:\n";
            std::cout << "1. Мечник (S)\n2. Копейщик (P)\n3. Легкий лучник (L)\n4. Тяжелый лучник (H)\n5. Катафракт (C)\n6. Легкий наездник (R)\n";
            std::cout << "Ваш выбор: ";
            type = getIntInput();

            if (type < 1 || type > 6) {
                std::cout << "Неверный тип юнита!\n";
            }
            else {
                std::cout << "Введите координату X: "; x = inputXY(field.getWidth() - 1);
                std::cout << "Введите координату Y: "; y = inputXY(field.getHeight() - 1);

                Base* targetBase = (choice == 1) ? myBase.get() : enemyBase.get();
                const ArmyFactory& factory = (choice == 1) ? static_cast<const ArmyFactory&>(myFactory) : static_cast<const ArmyFactory&>(enemyFactory);

                try {
                    auto unit = targetBase->createUnit(factory, type);
                    if (unit) field.addUnit(std::move(unit), x, y);
                }
                catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
            }
            field.removeDeadUnits();
            system("pause");
            break;
        }
        case 3: {
            int fx, fy, tx, ty;
            std::cout << "\nОткуда переместить? X и Y: ";
            fx = inputXY(field.getWidth() - 1); fy = inputXY(field.getHeight() - 1);
            std::cout << "Куда переместить? X и Y: ";
            tx = inputXY(field.getWidth() - 1); ty = inputXY(field.getHeight() - 1);
            try {
                field.gameMoveUnit(fx, fy, tx, ty);
                std::cout << "Юнит перемещен!\n";
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
            field.removeDeadUnits();
            system("pause");
            break;
        }
        case 4: {
            int x, y;
            std::cout << "\nВведите координаты юнита для удаления X и Y: ";
            x = inputXY(field.getWidth() - 1); y = inputXY(field.getHeight() - 1);
            field.removeUnit(x, y);
            std::cout << "Юнит удален.\n";
            system("pause");
            break;
        }
        case 5: {
            std::cout << "\n--- Юниты на поле ---\n";
            for (auto it = field.begin(); it != field.end(); ++it) {
                std::cout << "Клетка (" << it->x << "," << it->y << "): ";
                it->unit->printInfo();
                std::cout << "\n";
            }
            system("pause");
            break;
        }
        case 6: {
            std::cout << "\nСоздаем копию поля...\n";
            GameField copyField = field;
            field.removeUnit(0, 0);
            std::cout << "\n=== ОРИГИНАЛ ===\n"; field.print();
            std::cout << "\n=== КОПИЯ ===\n"; copyField.print();
            system("pause");
            break;
        }
        case 7: {
            runDemoScenarios();
            break;
        }
        case 8: {
            int chests, traps, altars, springs;
            int maxPerType = (field.getWidth() * field.getHeight()) / 4 - 1;

            std::cout << "\nМаксимум объектов каждого типа: " << maxPerType << "\n";
            std::cout << "Сколько сундуков создать? "; chests = getIntInput();
            std::cout << "Сколько ловушек создать? "; traps = getIntInput();
            std::cout << "Сколько алтарей создать? "; altars = getIntInput();
            std::cout << "Сколько источников создать? "; springs = getIntInput();

            if (chests > maxPerType || traps > maxPerType || altars > maxPerType || springs > maxPerType) {
                std::cout << "Ошибка: Превышено максимальное количество объектов!\n";
                system("pause");
                break;
            }

            auto placeRandom = [&](std::unique_ptr<NeutralObject> obj) {
                int attempts = 0;
                while (attempts < 1000) {
                    int rx = rand() % field.getWidth();
                    int ry = rand() % field.getHeight();
                    try { field.placeObject(std::move(obj), rx, ry); return true; }
                    catch (...) {}
                    attempts++;
                }
                return false;
                };

            for (int i = 0; i < chests; ++i) placeRandom(std::make_unique<Chest>());
            for (int i = 0; i < traps; ++i) placeRandom(std::make_unique<Trap>());
            for (int i = 0; i < altars; ++i) placeRandom(std::make_unique<Altar>());
            for (int i = 0; i < springs; ++i) placeRandom(std::make_unique<Spring>());

            std::cout << "Объекты успешно добавлены на поле!\n";
            system("pause");
            break;
        }
        case 9: {
            playGame(field, myFactory, enemyFactory, *myBase, *enemyBase);
            break;
        }
        case 10:
            std::cout << "Выход из программы...\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
            system("pause");
            break;
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    system("cls");
    std::cout << "========================================\n";
    std::cout << "      ДОБРО ПОЖАЛОВАТЬ В ИГРУ\n";
    std::cout << "========================================\n";

    int w, h, maxU;
    std::cout << "Введите ширину поля: "; w = getIntInput();
    std::cout << "Введите высоту поля: "; h = getIntInput();
    std::cout << "Введите максимальное количество юнитов: "; maxU = getIntInput();

    while (!(w > 0 && h > 0 && maxU >= 0 && maxU <= (w * h))) {
        setColor(12, 0);
        std::cout << "Ошибка ввода (возможно, одна из характеристик <= 0 или максимум юнитов больше, чем мест на поле)\n";
        setColor(7, 0);
        std::cout << "Введите ширину поля: "; w = getIntInput();
        std::cout << "Введите высоту поля: "; h = getIntInput();
        std::cout << "Введите максимальное количество юнитов: "; maxU = getIntInput();
    }

    GameField field(w, h, maxU);
    YourArmyFactory myFactory;
    EnemiesFactory enemyFactory;

    gameLoop(field, myFactory, enemyFactory);

    return 0;
}