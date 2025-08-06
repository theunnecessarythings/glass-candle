#pragma once

#include "sol/sol.hpp"
#include "scene.h"

class LuaScriptManager {
public:
    LuaScriptManager();
    ~LuaScriptManager();

    void executeScript(const std::string& script);
    void exposeNode(std::shared_ptr<Node> node);

private:
    sol::state lua;

    // Proxy struct for Node's position to allow direct x/y modification
    struct NodePositionProxy {
        Node* node;

        NodePositionProxy(Node* n) : node(n) {}

        float get_x() const;
        void set_x(float val);

        float get_y() const;
        void set_y(float val);
    };
};