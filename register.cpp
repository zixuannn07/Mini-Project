#include <iostream>
#include <sstream>
#include "ewaste.hpp"
#include <cmath>
using namespace std;

// ============================================================================
// Programmer : Tan Ee Joe
// Purpose    : Register a new E-Waste item.
// ============================================================================

void registerEWaste(EWasteRecord records[],
                    int &count,
                    int maxRecords,
                    const string& filename)
{
    // Check whether the array is full
    if (count >= maxRecords)
    {
        cout << "Record storage is full!" << endl;
        return;
    }

    EWasteRecord record;

    cout << "\n===== REGISTER E-WASTE =====" << endl;

    // Obtain ID
    record.id = getNonEmptyInput("Enter ID: ");


while (record.id == "0")
{
    cout << "ID cannot be 0!" << endl;

    record.id = getNonEmptyInput("Enter ID: ");
}

          
while (searchRecordByID(records, count, record.id) != -1)
{
    cout << "ID already exists! Please try again." << endl;

    record.id = getNonEmptyInput("Enter ID: ");
}

    // Obtain item name
    record.itemName = getNonEmptyInput("Enter item name: ");

    // Obtain weight
    string weightInput = getNonEmptyInput("Enter weight (kg): ");

    istringstream input(weightInput);
    char extra;

    while (!(input >> record.weight) ||
        !isfinite(record.weight) ||
        record.weight <= 0 ||
        (input >> extra))
    {
        cout << "Invalid weight!" << endl;
        string weightInput = getNonEmptyInput("Enter weight (kg): ");
        input.clear();
    input.str(weightInput);
    }

    // Set initial status
    record.status = "Not Recycled";
    record.collectionStatus = "Pending";

    // Add new record into the array
    records[count] = record;
    count++;

    // Save records
    if (saveRecords(records, count, filename))
    {
        cout << "E-Waste registered successfully!" << endl;
    }
    else
    {
        count--;
        cout << "Failed to save record!" << endl;
    }
}