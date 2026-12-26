#pragma once

class State {
    public:
    bool ready = false;
    virtual void _ready() = 0;
    virtual void _update() = 0;
    virtual void _draw() = 0;
    virtual void _process() = 0;
};


