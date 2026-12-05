#include <iostream>
#include <iomanip>
#include "ewaste.hpp"
using namespace std;

// ============================================================================
// Programmer : Tan Ee Joe
// Purpose    : Display all registered E-Waste records.
// ============================================================================


void viewRecords(const EWasteRecord records[], int count)
{
    cout << "\n===== E-WASTE RECORDS =====" << endl;

    // Check whether records exist
    if (count == 0)
    {
        cout << "No records available!" << endl;
        return;
    }

    // Display table headings
    cout << left
         << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(15) << "Weight(kg)"
         << setw(20) << "Recycling Status"
         << setw(20) << "Collection Status"
         << endl;

    // Display all records
    for (int i = 0; i < count; i++)
    {
        cout << left
             << setw(10) << records[i].id
             << setw(25) << records[i].itemName
             << setw(15) << fixed << setprecision(2)
             << records[i].weight
             << setw(20) << records[i].status
             << setw(20) << records[i].collectionStatus
             << endl;
    }

    cout << "\nTotal records: " << count << endl;
}