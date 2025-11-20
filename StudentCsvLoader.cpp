// StudentCsvLoader.cpp
#include "StudentCsvLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

// Simple CSV splitter assuming no quoted fields with commas
static std::vector<std::string> splitCsvLine(const std::string& line)
{
    std::vector<std::string> result;
    std::string current;
    for (char c : line)
    {
        if (c == ',')
        {
            result.push_back(current);
            current.clear();
        }
        else
        {
            current.push_back(c);
        }
    }
    // last field
    result.push_back(current);
    return result;
}

std::vector<StudentRow> loadStudentsFromCsv(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open CSV file: " + filename);
    }

    std::vector<StudentRow> rows;
    std::string line;

    // Read header and ignore (first line)
    if (!std::getline(file, line))
    {
        throw std::runtime_error("CSV file is empty: " + filename);
    }

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        auto fields = splitCsvLine(line);

        // Expecting exactly 10 columns as defined in students_demo.csv
        if (fields.size() != 10)
        {
            std::cerr << "Warning: Skipping malformed line (expected 10 columns, got "
                      << fields.size() << "): " << line << "\n";
            continue;
        }

        StudentRow row;

        row.student_id           = fields[0];
        row.name                 = fields[1];
        row.home_university      = fields[2];
        row.roll_number          = fields[3];
        row.branch               = fields[4];

        try
        {
            row.start_year = std::stoi(fields[5]);
        }
        catch (...)
        {
            row.start_year = 0;  // fallback, should not happen with our demo CSV
        }

        row.iiit_current_courses  = fields[6];
        row.iiit_previous_courses = fields[7];
        row.iit_current_courses   = fields[8];
        row.iit_previous_courses  = fields[9];

        rows.push_back(std::move(row));
    }

    return rows;
}
