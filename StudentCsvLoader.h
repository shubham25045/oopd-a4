// StudentCsvLoader.h
#pragma once

#include <string>
#include <vector>
#include "StudentRow.h"

std::vector<StudentRow> loadStudentsFromCsv(const std::string& filename);
