// Q4_Iterators.cpp
#include "Q4_Iterators.h"

#include <algorithm>
#include <iostream>

void handleQuestion4(const std::vector<StudentRow>& rows)
{
    if (rows.empty())
    {
        std::cout << "No records available.\n";
        return;
    }

    std::size_t n = rows.size();
    std::vector<std::size_t> indices(n);
    for (std::size_t i = 0; i < n; ++i)
        indices[i] = i;

    // Sort indices by student name (you could also sort by roll_number)
    std::sort(indices.begin(), indices.end(),
              [&](std::size_t a, std::size_t b)
              {
                  return rows[a].name < rows[b].name;
              });

    // -----------------------------
    // Original insertion order
    // -----------------------------
    std::cout << "\n===== Records in Insertion Order (direct vector iterator) =====\n";
    for (auto it = rows.begin(); it != rows.end(); ++it)
    {
        const auto& r = *it;
        std::cout << r.student_id << " | " << r.name
                  << " | " << r.home_university
                  << " | " << r.roll_number << "\n";
    }

    // -----------------------------
    // Sorted order (index iterators)
    // -----------------------------
    std::cout << "\n===== Records in Sorted Order by Name (index-based iterator) =====\n";
    for (auto idxIt = indices.begin(); idxIt != indices.end(); ++idxIt)
    {
        const auto& r = rows[*idxIt];
        std::cout << r.student_id << " | " << r.name
                  << " | " << r.home_university
                  << " | " << r.roll_number << "\n";
    }
}
