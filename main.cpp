#include <iostream>
#include <string>
#include <vector>
#include <limits>

#include "StudentRow.h"
#include "StudentCsvLoader.h"

#include "Q1_GenericModel.h"
#include "Q2_OOPDTracking.h"
#include "Q3_ParallelSort.h"
#include "Q4_Iterators.h"
#include "Q5_FastQuery.h"

// ---------- Helper: print menu ----------

void printMenu()
{
    std::cout << "\n======= University ERP Demo =======\n";
    std::cout << "1. Question 1 - Generic Student/Course model (different types)\n";
    std::cout << "2. Question 2 - OOPD course tracking (IIIT + IIT course systems)\n";
    std::cout << "3. Question 3 - Parallel sorting of student records\n";
    std::cout << "4. Question 4 - Iterators for insertion order vs sorted views\n";
    std::cout << "5. Question 5 - Fast query: students with grade >= 9 in a course\n";
    std::cout << "0. Exit\n";
    std::cout << "Enter your choice: ";
}

int main()
{
    const std::string csvFile = "students_demo.csv";  // make sure this file exists next to the executable

    std::cout << "Loading student data from: " << csvFile << " ...\n";

    std::vector<StudentRow> rows;
    try
    {
        rows = loadStudentsFromCsv(csvFile);
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Error loading CSV: " << ex.what() << "\n";
        return 1;
    }

    if (rows.empty())
    {
        std::cerr << "No student records loaded. Check your CSV file.\n";
        return 1;
    }

    std::cout << "Loaded " << rows.size() << " student records.\n";

    int choice = -1;
    do
    {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input, please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            std::cout << "\n--- Running Question 1 demo ---\n";
            handleQuestion1(rows);
            break;

        case 2:
            std::cout << "\n--- Running Question 2 demo ---\n";
            handleQuestion2(rows);
            break;

        case 3:
            std::cout << "\n--- Running Question 3 demo ---\n";
            handleQuestion3(rows);
            break;

        case 4:
            std::cout << "\n--- Running Question 4 demo ---\n";
            handleQuestion4(rows);
            break;

        case 5:
            std::cout << "\n--- Running Question 5 demo ---\n";
            handleQuestion5(rows);
            break;

        case 0:
            std::cout << "Exiting...\n";
            break;

        default:
            std::cout << "Unknown choice. Please try again.\n";
            break;
        }

    } while (choice != 0);

    return 0;
}
