#pragma once

#include <string>
#include <vector>
#include <utility>
#include "StudentRow.h"

// ======================================================
// Generic Student class for Question 1
// ======================================================
//
// RollType        : type of roll number (std::string or unsigned int)
// CourseIdType    : type used for course identifiers (e.g. std::string, int)
// GradeType       : type used for grades (e.g. double)
//
// This ONE class can be instantiated differently per university.
// ======================================================

template<typename RollType, typename CourseIdType, typename GradeType>
class Student
{
public:
    std::string name;
    RollType    roll_number;
    std::string branch;
    int         start_year;

    // courses currently being taken (just IDs)
    std::vector<CourseIdType> current_courses;

    // previous courses with grades
    struct PreviousCourse
    {
        CourseIdType course_id;
        GradeType    grade;
    };
    std::vector<PreviousCourse> previous_courses;

    Student(const std::string& name,
            const RollType& roll_number,
            const std::string& branch,
            int start_year)
        : name(name),
          roll_number(roll_number),
          branch(branch),
          start_year(start_year)
    {}
};

// Type aliases to make life easier:
using IIITStudent = Student<std::string, std::string, double>;   // roll = string, course = string
using IITStudent  = Student<unsigned int, int, double>;          // roll = uint, course = int

// Question 1 handler
void handleQuestion1(const std::vector<StudentRow>& rows);
