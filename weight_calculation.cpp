// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Calculate Total Registered Weight
// ============================================================================
#include <iostream>
#include <iomanip>
#include "ewaste.h"

// Programmer: CHAN ZI XUAN
// Purpose: Return the weight of all registered records in kg.
double calculateTotalWeight(const EWasteRecord records[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        total += records[i].weight;
    }
    return total;
}

// programmer: CHAN ZI XUAN
// Purpose: Calculate the weight of records already collected.
double calculateCollectedWeight(const EWasteRecord records[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        if (records[i].collectionStatus == "Collected")
        {
            total += records[i].weight;
        }
    }
    return total;
}

// Programmer: CHAN ZI XUAN
// Purpose: Display registered and collected weights.
void displayTotalWeight(const EWasteRecord records[], int count)
{
    cout << fixed << setprecision(2);
    cout << "\n--- TOTAL REGISTERED WEIGHT ---\n";
    cout << "Number of records      : " << count << "\n";
    cout << "Total registered weight: " << calculateTotalWeight(records, count) << " kg\n";
    cout << "Total collected weight : " << calculateCollectedWeight(records, count) << " kg\n";
}

