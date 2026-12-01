#pragma once
#include <memory>
#include <string>
#include "Building.h"

class BuildingFactory {
public:
    static std::unique_ptr<Building> createBuilding(const std::string& type, int color, int x, int y) {
        if (type == "hospital") return std::make_unique<Hospital>(color, x, y);
        if (type == "academy") return std::make_unique<Academy>(color, x, y);
        return nullptr;
    }
};