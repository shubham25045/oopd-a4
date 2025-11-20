// Q5_FastQuery.cpp
#include "Q5_FastQuery.h"

#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct CourseGradeEntry
{
    const StudentRow* student;
    double grade;
};

static std::vector<std::string> splitQ5(const std::string& s, char delim)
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

// Parse "MTH101|9.2;PHY101|8.5" or "101|9.1;115|8.9"
// and add entries with grade >= 9 into the map.
static void indexPreviousCourses(
    const StudentRow& row,
    const std::string& rawPrevCourses,
    std::unordered_map<std::string, std::vector<CourseGradeEntry>>& index)
{
    auto entries = splitQ5(rawPrevCourses, ';');
    for (const auto& e : entries)
    {
        auto parts = splitQ5(e, '|');
        if (parts.size() != 2)
            continue;

        const std::string& courseId = parts[0];
        double grade = 0.0;
        try {
            grade = std::stod(parts[1]);
        } catch (...) {
            continue;
        }

        if (grade >= 9.0)
        {
            index[courseId].push_back(CourseGradeEntry{ &row, grade });
        }
    }
}

void handleQuestion5(const std::vector<StudentRow>& rows)
{
    if (rows.empty())
    {
        std::cout << "No records to index.\n";
        return;
    }

    // Build index: courseId -> list of students (grade >= 9 in that course)
    std::unordered_map<std::string, std::vector<CourseGradeEntry>> courseIndex;

    for (const auto& row : rows)
    {
        // Index IIIT-style course codes (strings)
        if (!row.iiit_previous_courses.empty())
            indexPreviousCourses(row, row.iiit_previous_courses, courseIndex);

        // Index IIT-style course numbers as strings (e.g. "101", "203")
        if (!row.iit_previous_courses.empty())
            indexPreviousCourses(row, row.iit_previous_courses, courseIndex);
    }

    std::cout << "\n===== Fast Course Query (grade >= 9) =====\n";
    std::cout << "Enter a course ID to search (e.g., MTH101 or 101): ";

    std::string queryCourse;
    std::cin >> queryCourse;

    auto it = courseIndex.find(queryCourse);
    if (it == courseIndex.end())
    {
        std::cout << "No students found with grade >= 9 in course " << queryCourse << ".\n";
        return;
    }

    const auto& entries = it->second;

    std::cout << "\nStudents with grade >= 9 in course " << queryCourse << ":\n";
    for (const auto& entry : entries)
    {
        const StudentRow* s = entry.student;
        std::cout << s->student_id << " | " << s->name
                  << " | " << s->home_university
                  << " | Roll: " << s->roll_number
                  << " | Grade: " << entry.grade << "\n";
    }
}
