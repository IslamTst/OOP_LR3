#include "ConfigurableRenderer.h"
#include <fstream>
#include <set>

ConfigurableRenderer::ConfigurableRenderer(const std::string& fileName)
    : Renderer(), configLoaded(true)
{
    configLoaded = loadConfig(fileName);
    if (!configLoaded) {
        Renderer::operator=(Renderer());
    }
}



bool ConfigurableRenderer::loadConfig(const std::string& fileName) {
    std::ifstream input(fileName);
    if (!input) {
        return false;
    }

    std::set<std::string> loadedKeys;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();

        }


        if (line.empty()) {
            continue;
        }
        std::size_t separator = line.find('=');
        if (separator == std::string::npos || separator == 0 || separator + 1 >= line.size()) {
            return false;
        }



        std::string key = line.substr(0, separator);
        std::string value = line.substr(separator + 1);
        if (loadedKeys.count(key) != 0 || !applySetting(key, value)) {
            return false;
        }
        loadedKeys.insert(key);
    }

    return !input.bad() && loadedKeys.size() == 9;
}


std::string ConfigurableRenderer::colorFromName(const std::string& name) const {
    if (name == "red") return "\033[31m";
    if (name == "green") return "\033[32m";
    if (name == "yellow") return "\033[33m";
    if (name == "blue") return "\033[34m";
    if (name == "magenta") return "\033[35m";
    if (name == "cyan") return "\033[36m";
    if (name == "white") return "\033[37m";
    return "";
}

bool ConfigurableRenderer::applySetting(
    const std::string& key,
    const std::string& value
) {
    if (key == "empty_symbol") emptySymbol = value + " ";
    else if (key == "wall_symbol") wallSymbol = value + " ";
    else if (key == "terrain_symbol") terrainSymbol = value + " ";
    else if (key == "factory_symbol") factorySymbol = value + " ";
    else if (key == "player_symbol") playerSymbol = value + " ";
    else if (key == "enemy_symbol") enemySymbol = value + " ";
    else if (key == "enemy_color") {
        enemyColor = colorFromName(value);
        if (enemyColor.empty()) return false;
    }
    else if (key == "impassable_color") {
        impassableColor = colorFromName(value);
        if (impassableColor.empty()) return false;
    }
    else if (key == "status_color") {
        statusColor = colorFromName(value);
        if (statusColor.empty()) return false;
    }
    else {
        return false;
    }
    return !value.empty();
}

bool ConfigurableRenderer::isConfigLoaded() const {
    return configLoaded;
}
