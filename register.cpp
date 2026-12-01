#include <iostream>
#include <limits>
#include <sstream>
#include "ewaste.hpp"
using namespace std;

// ============================================================================
// Programmer : Tan Ee Joe
// Purpose    : Register a new E-Waste item.
// ============================================================================

void registerEWaste(vector<EWasteRecord>& records,
                    const string& filename)
{
    EWasteRecord record;

    cout << "\n===== REGISTER E-WASTE =====" << endl;

    // Obtain ID
    record.id = getNonEmptyInput("Enter ID: ");

    // Check for duplicate ID
    if (searchRecordByID(records, record.id) != -1)
    {
        cout << "ID already exists!" << endl;
        return;
    }

    // Obtain item name
    record.itemName = getNonEmptyInput("Enter item name: ");

    // Obtain weight
    string weightInput = getNonEmptyInput("Enter weight (kg): ");
    istringstream input(weightInput);
    char extra;

    if (!(input >> record.weight) || record.weight <= 0 || (input >> extra))
    {
    cout << "Invalid weight!\n";
    return;
    }

    // Set initial status
    record.status = "Not Recycled";
    record.collectionStatus = "Pending";

    // Add new record
    records.push_back(record);

    // Save records
    if (saveRecords(records, filename))
    {
        cout << "E-Waste registered successfully!" << endl;
    }
    else
    {
        records.pop_back();
        cout << "Failed to save record!" << endl;
    }
}