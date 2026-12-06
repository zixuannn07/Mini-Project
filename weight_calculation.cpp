// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Calculate Total Registered Weight
// ============================================================================
#include <iostream>
#include <iomanip>
#include "ewaste.h"

// Returns the weight of ALL records in kg.
double calculateTotalWeight(const EWasteRecord records[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        total += records[i].weight;
    }
    return total;
}

// Programmer: CHAN ZI XUAN
// Purpose: Display the number of records and their total weight.
void displayTotalWeight(const EWasteRecord records[], int count)
{
    cout << fixed << setprecision(2);
    cout << "\n--- TOTAL REGISTERED WEIGHT ---\n";
    cout << "Number of records      : " << count << "\n";
    cout << "Total registered weight: " << calculateTotalWeight(records, count) << " kg\n";
}
