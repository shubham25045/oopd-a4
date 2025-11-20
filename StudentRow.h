// StudentRow.h
#pragma once

#include <string>

struct StudentRow
{
    std::string student_id;
    std::string name;
    std::string home_university;   // "IIIT-Delhi" or "IIT-Delhi"
    std::string roll_number;       // Will later be interpreted as string or unsigned int
    std::string branch;
    int         start_year;

    // Raw string fields exactly as in CSV
    std::string iiit_current_courses;   // e.g. "CS201;CS203;CS205"
    std::string iiit_previous_courses;  // e.g. "MTH101|8.5;PHY101|9.0"
    std::string iit_current_courses;    // e.g. "101;203;307"
    std::string iit_previous_courses;   // e.g. "101|8.9;203|9.2"
};
