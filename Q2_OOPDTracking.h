// Q2_OOPDTracking.h
#pragma once

#include <vector>
#include "Q1_GenericModel.h"  // brings in Student template, IIITStudent, IITStudent, StudentRow

// Tracks OOPD students of IIIT-Delhi and shows that we can
// also handle IIT-Delhi's integer-style course numbering.
void handleQuestion2(const std::vector<StudentRow>& rows);
