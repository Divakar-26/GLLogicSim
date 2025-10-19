#pragma once
#include "InputNode.h"

class OutputNode : public InputNode{
    public:

        OutputNode(float x, float y, bool state = false);
        void Draw(Render2D  & renderer) override;

        bool isHovered(float mousex, float mousey) override;

};