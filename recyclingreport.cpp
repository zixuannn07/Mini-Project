#include "ewaste.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================================
// Programmer : Gan Ee Hom
// Purpose    : Generate a report showing recycling percentage
// and overall recycling statistics.
// ============================================================================

void generateRecyclingReport(const EWasteRecord records[], int count)
{
    double totalWeight = calculateTotalWeight(records, count);
    double recycledWeight = calculateRecycledWeight(records, count);
    double percentage = 0.0;

    int recycledCount = 0;
    int notRecycledCount = 0;

    for (int i = 0; i < count; i++)
    {
        if (records[i].status == "Recycled")
        {
            recycledCount++;
        }
        else if (records[i].status == "Not Recycled")
        {
            notRecycledCount++;
        }
    }

    if (totalWeight > 0)
    {
        percentage = (recycledWeight / totalWeight) * 100;
    }

    cout << "\n========== RECYCLING REPORT ==========\n";

    cout << fixed << setprecision(2);

    cout << "Total Registered Records: "<< count << endl;

    cout << "Total Registered Weight: "<< totalWeight << " kg" << endl;

    cout << "Total Recycled Weight: "<< recycledWeight << " kg" << endl;

    cout << "Recycling Percentage (by registered weight): "<< percentage << "%" << endl;

    cout << "\n========== RECYCLING STATISTICS ==========\n";

    cout << "Recycled Items: " << recycledCount << endl;

    cout << "Not Recycled Items: " << notRecycledCount << endl;

    cout << "=========================================\n";
}
