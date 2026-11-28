// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Calculate Total Registered Weight
// ============================================================================
#include <iostream>
#include <iomanip>
#include "ewaste.h"

// Returns the weight of ALL records in kg.
double calculateTotalWeight(const vector<EWasteRecord>& records)
{
    double total = 0.0;
    for (size_t i = 0; i < records.size(); i++)
    {
        total += records[i].weight;
    }
    return total;
}

void displayTotalWeight(const vector<EWasteRecord>& records)
{
    cout << fixed << setprecision(2);
    cout << "\n--- TOTAL REGISTERED WEIGHT ---\n";
    cout << "Number of records      : " << records.size() << "\n";
    cout << "Total registered weight: " << calculateTotalWeight(records) << " kg\n";
}