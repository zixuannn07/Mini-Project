#include <iostream>
#include <sstream>
#include "ewaste.hpp"
#include <cmath>
using namespace std;

// ============================================================================
// Programmer : Tan Ee Joe
// Purpose    : Register a new E-Waste item.
// ============================================================================

void registerEWaste(EWasteRecord *&records,
                    int &count,
                    int &capacity,
                    const string& filename)
{
    EWasteRecord record;

    cout << "\n===== REGISTER E-WASTE =====" << endl;

    // Obtain ID
    record.id = getNonEmptyInput("Enter ID: ");
    if (record.id == "0")
    {
        cout << "ID cannot be 0!" << endl;
        return;
    }

    // Check for duplicate ID
    if (searchRecordByID(records, count, record.id) != -1)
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

    
    if (!(input >> record.weight) ||
        !isfinite(record.weight) ||
        record.weight <= 0 ||
        record.weight > MAX_WEIGHT || 
        (input >> extra))
    {
        cout << "Invalid weight!" << endl;
        return;
    }

    
    // Set initial status
    record.status = "Not Recycled";
    record.collectionStatus = "Pending";

    // Expand the array if needed.
    if (!ensureCapacity(records, capacity, count))
    {
        cout << "Not enough memory to register another record!" << endl;
        return;
    }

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