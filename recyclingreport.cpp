#include "ewaste.h"
#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================================
// Programmer : Gan Ee Hom
// Purpose    : Generate a report showing recycling percentage
// and overall recycling statistics.
// ============================================================================


// Rows: Pending / Collected. Columns: Not Recycled / Recycled.
class RecyclingStatistics
{
private:
    int statistics[2][2];
public:

    // programmer: Gan Ee Hom
    // Purpose: Initialize all counters to zero.
    RecyclingStatistics()
    {
        for (int row = 0; row < 2; row++)
        {
            for (int col = 0; col < 2; col++)
            {
                statistics[row][col] = 0;
            }
        }
    }

    // programmer: Gan Ee Hom
    // Purpose: Count one item in the appropriate cell.
    void addRecord(const EWasteRecord& record)
    {
        int row = 0;
        int col = 0;
        if (record.collectionStatus == "Collected") row = 1;
        if (record.status == "Recycled") col = 1;
        statistics[row][col]++;
    }

    // programmer: Gan Ee Hom
    // Purpose: Display the collection/recycling status table.
    void display()
    {
        string rowNames[2] = {"Pending", "Collected"};
        cout << "\n--- COLLECTION AND RECYCLING ---\n";
        cout << left << setw(16) << "Collection" << setw(18)
             << "Not Recycled" << setw(12) << "Recycled" << endl;
        for (int row = 0; row < 2; row++)
        {
            cout << left << setw(16) << rowNames[row];
            for (int col = 0; col < 2; col++)
            {
                cout << setw(col == 0 ? 18 : 12) << statistics[row][col];
            }
            cout << endl;
        }
    }
};

// programmer: Gan Ee Hom
// Purpose: Generate the recycling report.
void generateRecyclingReport(const EWasteRecord records[], int count)
{
    double totalWeight = calculateTotalWeight(records, count);
    double recycledWeight = calculateRecycledWeight(records, count);
    double percentage = 0.0;

    RecyclingStatistics statistics;
    int recycledCount = 0;
    int notRecycledCount = 0;

    for (int i = 0; i < count; i++)
    {
        statistics.addRecord(records[i]);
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

    statistics.display();
    cout << "=========================================\n";
}

