// Q2_OOPDTracking.cpp
#include "Q2_OOPDTracking.h"

#include <iostream>
#include <sstream>

// Reuse simple split helper
static std::vector<std::string> splitQ2(const std::string& s, char delim)
{
    std::vector<std::string> result;
    std::string item;
    std::stringstream ss(s);
    while (std::getline(ss, item, delim))
    {
        if (!item.empty())
            result.push_back(item);
    }
    return result;
}

// Parse "CS201;CS203;CS205" -> vector<string>
static std::vector<std::string> parseCourseIdsStringQ2(const std::string& raw)
{
    return splitQ2(raw, ';');
}

// Parse "201;305;210" -> vector<int>
static std::vector<int> parseCourseIdsIntQ2(const std::string& raw)
{
    std::vector<int> result;
    for (const auto& part : splitQ2(raw, ';'))
    {
        try {
            result.push_back(std::stoi(part));
        } catch (...) {
            // ignore malformed
        }
    }
    return result;
}

void handleQuestion2(const std::vector<StudentRow>& rows)
{
    const std::string OOPD_IIIT_CODE = "CS201";  // we treat CS201 as OOPD at IIIT-Delhi

    std::vector<IIITStudent> oopd_students;

    // Build typed IIIT students who are taking OOPD (CS201)
    for (const auto& row : rows)
    {
        if (row.home_university != "IIIT-Delhi")
            continue;

        auto currentIIIT = parseCourseIdsStringQ2(row.iiit_current_courses);

        bool takesOOPD = false;
        for (const auto& c : currentIIIT)
        {
            if (c == OOPD_IIIT_CODE)
            {
                takesOOPD = true;
                break;
            }
        }
        if (!takesOOPD)
            continue;

        IIITStudent s(row.name,
                      row.roll_number,    // string roll
                      row.branch,
                      row.start_year);

        s.current_courses = currentIIIT;
        // For Q2 we don’t need previous courses here; focus on tracking OOPD

        oopd_students.push_back(std::move(s));
    }

    // Also show that we can understand IIT-Delhi's INT course numbering
    // for the same IIIT students (they are allowed to take IIT courses).
    std::cout << "\n===== OOPD Students of IIIT-Delhi (Course: " << OOPD_IIIT_CODE << ") =====\n";

    for (const auto& row : rows)
    {
        if (row.home_university != "IIIT-Delhi")
            continue;

        auto currentIIIT = parseCourseIdsStringQ2(row.iiit_current_courses);

        bool takesOOPD = false;
        for (const auto& c : currentIIIT)
        {
            if (c == OOPD_IIIT_CODE)
            {
                takesOOPD = true;
                break;
            }
        }
        if (!takesOOPD)
            continue;

        // Parse IIT courses as integers to show compatibility with numeric system
        auto iitCourses = parseCourseIdsIntQ2(row.iit_current_courses);

        std::cout << "Name: " << row.name
                  << " | Roll (string): " << row.roll_number
                  << " | Branch: " << row.branch
                  << " | Year: " << row.start_year << "\n";

        std::cout << "   IIIT current courses (string codes): ";
        for (const auto& c : currentIIIT)
            std::cout << c << " ";
        std::cout << "\n";

        std::cout << "   IIT current courses (integer codes): ";
        for (int cid : iitCourses)
            std::cout << cid << " ";
        std::cout << "\n\n";
    }

    std::cout << "Total OOPD (CS201) students found in IIIT-Delhi: "
              << oopd_students.size() << "\n";
}
