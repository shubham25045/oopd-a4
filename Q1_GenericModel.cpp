// Q1_GenericModel.cpp
#include "Q1_GenericModel.h"

#include <iostream>
#include <sstream>

// ----------------- Small string helpers -----------------

static std::vector<std::string> split(const std::string& s, char delim)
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
static std::vector<std::string> parseCourseIdsString(const std::string& raw)
{
    return split(raw, ';');
}

// Parse "201;305;210" -> vector<int>
static std::vector<int> parseCourseIdsInt(const std::string& raw)
{
    std::vector<int> result;
    for (const auto& part : split(raw, ';'))
    {
        try {
            result.push_back(std::stoi(part));
        } catch (...) {
            // ignore malformed entries for now
        }
    }
    return result;
}

// Parse "MTH101|8.5;PHY101|9.0" -> vector< pair<string,double> >
static std::vector<IIITStudent::PreviousCourse>
parsePrevCoursesString(const std::string& raw)
{
    std::vector<IIITStudent::PreviousCourse> result;
    auto entries = split(raw, ';');
    for (const auto& e : entries)
    {
        auto parts = split(e, '|');
        if (parts.size() != 2) continue;

        IIITStudent::PreviousCourse pc;
        pc.course_id = parts[0];
        try {
            pc.grade = std::stod(parts[1]);
        } catch (...) {
            pc.grade = 0.0;
        }
        result.push_back(pc);
    }
    return result;
}

// Parse "101|8.9;203|9.2" -> vector< pair<int,double> >
static std::vector<IITStudent::PreviousCourse>
parsePrevCoursesInt(const std::string& raw)
{
    std::vector<IITStudent::PreviousCourse> result;
    auto entries = split(raw, ';');
    for (const auto& e : entries)
    {
        auto parts = split(e, '|');
        if (parts.size() != 2) continue;

        IITStudent::PreviousCourse pc;
        try {
            pc.course_id = std::stoi(parts[0]);
        } catch (...) {
            continue;
        }
        try {
            pc.grade = std::stod(parts[1]);
        } catch (...) {
            pc.grade = 0.0;
        }
        result.push_back(pc);
    }
    return result;
}

// Roll number parsing for IIT-Delhi
static unsigned int parseUnsigned(const std::string& s)
{
    try {
        return static_cast<unsigned int>(std::stoul(s));
    } catch (...) {
        return 0;
    }
}


// ======================================================
//                handleQuestion1
// ======================================================

void handleQuestion1(const std::vector<StudentRow>& rows)
{
    std::vector<IIITStudent> iiit_students;
    std::vector<IITStudent>  iit_students;

    // Build typed students from raw CSV rows
    for (const auto& row : rows)
    {
        if (row.home_university == "IIIT-Delhi")
        {
            IIITStudent s(row.name,
                          row.roll_number,   // string roll
                          row.branch,
                          row.start_year);

            // courses & previous courses use string course codes
            s.current_courses  = parseCourseIdsString(row.iiit_current_courses);
            s.previous_courses = parsePrevCoursesString(row.iiit_previous_courses);

            iiit_students.push_back(std::move(s));
        }
        else if (row.home_university == "IIT-Delhi")
        {
            IITStudent s(row.name,
                         parseUnsigned(row.roll_number),   // numeric roll
                         row.branch,
                         row.start_year);

            // IIT current/previous courses use int course IDs
            s.current_courses  = parseCourseIdsInt(row.iit_current_courses);
            s.previous_courses = parsePrevCoursesInt(row.iit_previous_courses);

            iit_students.push_back(std::move(s));
        }
    }

    // ----------------------------
    // Print IIIT-Delhi students
    // ----------------------------
    std::cout << "\n===== IIIT-Delhi Students "
              << "(RollType = std::string, CourseIdType = std::string) =====\n";

    for (const auto& s : iiit_students)
    {
        std::cout << "Name: "   << s.name
                  << " | Roll (string): " << s.roll_number
                  << " | Branch: " << s.branch
                  << " | Year: "   << s.start_year
                  << "\n   Current courses: ";

        for (const auto& c : s.current_courses)
            std::cout << c << " ";
        std::cout << "\n   Previous courses with grades: ";

        for (const auto& pc : s.previous_courses)
            std::cout << "[" << pc.course_id << " : " << pc.grade << "] ";
        std::cout << "\n\n";
    }

    // ----------------------------
    // Print IIT-Delhi students
    // ----------------------------
    std::cout << "\n===== IIT-Delhi Students "
              << "(RollType = unsigned int, CourseIdType = int) =====\n";

    for (const auto& s : iit_students)
    {
        std::cout << "Name: "   << s.name
                  << " | Roll (unsigned int): " << s.roll_number
                  << " | Branch: " << s.branch
                  << " | Year: "   << s.start_year
                  << "\n   Current courses: ";

        for (const auto& c : s.current_courses)
            std::cout << c << " ";
        std::cout << "\n   Previous courses with grades: ";

        for (const auto& pc : s.previous_courses)
            std::cout << "[" << pc.course_id << " : " << pc.grade << "] ";
        std::cout << "\n\n";
    }
}
