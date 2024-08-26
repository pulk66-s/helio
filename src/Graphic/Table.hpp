#pragma once

#include "Graphic/Frame/AFrame.hpp"
#include "Graphic/Text.hpp"
#include <map>
#include <vector>
#include <ranges>
#include <algorithm>

namespace graphic::frame
{
    class Table : public AFrame
    {
    private:
        int columns;
        std::vector<std::vector<Text>> rows = {};

        void setupRows();

    public:
        Table(std::string label, int columns, std::vector<std::vector<Text>> rows);
        Table(std::string label, int columns, std::vector<std::vector<std::string>> rows);
        Table(std::string label, int columns, std::vector<std::string> cols);
        void update();
        void addRow(std::vector<Text> row);
        std::vector<std::string> getRow(std::size_t idx);
        void updateRow(std::size_t idx, std::vector<std::string> row);
    };
} // namespace graphic::frame
