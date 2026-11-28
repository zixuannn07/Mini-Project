// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Update Recycling Status (Recycled / Not Recycled)
// ============================================================================
#include <iostream>
#include "ewaste.hpp"

void updateRecyclingStatus(vector<EWasteRecord>& records, const string& filename)
{
    cout << "\n--- UPDATE RECYCLING STATUS ---\n";

    if (records.empty())
    {
        cout << "There are no records to update.\n";
        return;
    }

    viewRecords(records);

    string id = getNonEmptyInput("Enter the ID of the record to update (0 to cancel): ");
    if (id == "0")
    {
        cout << "Update cancelled.\n";
        return;
    }

    int index = searchRecordByID(records, id);
    if (index == -1)
    {
        cout << "Error: no record with ID " << id << " was found.\n";
        return;
    }

    EWasteRecord *rec = &records[index];

    cout << "\nSelected record:\n";
    displayRecordRow(rec);
    cout << "\n  1. Recycled\n  2. Not Recycled\n";
    int option = getMenuChoice(1, 2);

    string newStatus = (option == 1) ? "Recycled" : "Not Recycled";

    if (rec->status == newStatus)
    {
        cout << "No change: this item is already marked as " << newStatus << ".\n";
        return;
    }

    string oldStatus = rec->status;
    rec->status = newStatus;

    if (saveRecords(records, filename))
    {
        cout << "Status of ID " << rec->id << " updated to " << newStatus << ".\n";
    }
    else
    {
        rec->status = oldStatus;      // undo if the file was not saved
        cout << "Failed to save the change!\n";
    }
}