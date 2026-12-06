#include "ewaste.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================================
// Programmer: Gan Ee Hom
// Purpose: Calculate the total weight of recycled E-Waste.
// ============================================================================

double calculateRecycledWeight(const EWasteRecord records[], int count)
{
    double totalWeight = 0.0;

    for (int i = 0; i < count; i++)
    {
        if (records[i].status == "Recycled")
        {
            totalWeight += records[i].weight;
        }
    }

    return totalWeight;
}


// ============================================================================
// programmer: Gan Ee Hom
// Purpose: Display the recycled weight when the user selects option 8.
// ============================================================================

void displayRecycledWeight(const EWasteRecord records[], int count)
{
    cout << fixed << setprecision(2);
    cout << "\n===== RECYCLED WEIGHT =====" << endl;
    cout << "Total Recycled Weight: " << calculateRecycledWeight(records, count)
         << " kg" << endl;
}

