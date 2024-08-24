#pragma once

namespace graphic
{
    class IFrame
    {
    public:
        virtual void init() = 0;
        virtual void update() = 0;
        virtual void destroy() = 0;
    };
}; // namespace graphic
