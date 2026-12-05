#ifndef EWASTE_HPP
#define EWASTE_HPP
#include "ewaste.h"

// ============================================================================
// Programmer: Tan Ee Joe
// Purpose: Declare the registration function.
// ============================================================================


void registerEWaste(EWasteRecord records[],
                    int &count,
                    int maxRecords,
                    const string& filename);

// Purpose: Declare the display function.

void viewRecords(const EWasteRecord records[],
                 int count);

#endif