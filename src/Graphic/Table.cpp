#include "Graphic/Table.hpp"
#include "Graphic/imgui.hpp"
#include <iostream>

namespace graphic::frame
{
    Table::Table(std::string label, int columns, std::vector<std::vector<Text>> rows)
    {
        this->name = label;
        this->columns = columns;
        this->rows = rows;
    }

    Table::Table(std::string label, int columns, std::vector<std::string> cols)
    {
        this->name = label;
        this->columns = columns;

        std::vector<Text> texts = {};

        for (std::string col : cols)
        {
            texts.push_back(Text(col));
        }
        this->rows.push_back(texts);
    }

    Table::Table(std::string label, int columns, std::vector<std::vector<std::string>> rows)
    {
        this->name = label;
        this->columns = columns;

        for (std::vector<std::string> row : rows)
        {
            std::vector<Text> texts = {};

            for (std::string col : row)
            {
                texts.push_back(Text(col));
            }
            this->rows.push_back(texts);
        }
    }

    void Table::setupRows()
    {
        for (int i = 0; i < this->rows.size(); i++)
        {
            std::vector<Text> row = this->rows[i];

            ImGui::TableNextRow();
            for (Text value : row)
            {
                ImGui::TableNextColumn();
                value.update();
            }
        }
    }

    void Table::update()
    {
        if (!this->updateStart())
            return;
        if (!ImGui::BeginTable(this->name.c_str(), this->columns, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit))
            return;
        this->setupRows();
        ImGui::EndTable();
        this->updateEnd();
    }

    void Table::addRow(std::vector<Text> row)
    {
        this->rows.push_back(row);
    }

    std::vector<std::string> Table::getRow(std::size_t idx)
    {
        std::vector<Text> row = this->rows[idx + 1];
        std::vector<std::string> strings = {};

        for (Text value : row)
            strings.push_back(value.getValue());
        return strings;
    }

    void Table::updateRow(std::size_t idx, std::vector<std::string> row)
    {
        while (this->rows.size() <= idx + 1)
        {
            std::vector<Text> row = {};

            for (int i = 0; i < this->rows[0].size(); i++)
                row.push_back(Text(""));
            this->rows.push_back(row);
        }
        for (int i = 0; i < row.size(); i++)
        {
            this->rows[idx + 1][i].setValue(row[i]);
        }
    }
} // namespace graphic::frame
