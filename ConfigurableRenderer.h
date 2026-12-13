#pragma once

#include <string>
#include "renderer.h"

class ConfigurableRenderer : public Renderer {
private:
    bool configLoaded;


    bool loadConfig(const std::string& fileName);
    std::string colorFromName(const std::string& name) const;
    bool applySetting(const std::string& key, const std::string& value);

    

public:
    explicit ConfigurableRenderer(const std::string& fileName = "render.cfg");
    bool isConfigLoaded() const override;
};
