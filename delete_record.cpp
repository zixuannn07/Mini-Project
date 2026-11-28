// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Delete Records (remove wrong/unwanted records)
// ============================================================================
#include <iostream>
#include "ewaste.hpp"

void deleteRecord(vector<EWasteRecord>& records, const string& filename)
{
    cout << "\n--- DELETE RECORD ---\n";

    if (records.empty())
    {
        cout << "There are no records to delete.\n";
        return;
    }

    viewRecords(records);

    string id = getNonEmptyInput("Enter the ID of the record to delete (0 to cancel): ");
    if (id == "0")
    {
        cout << "Delete cancelled.\n";
        return;
    }

    int index = searchRecordByID(records, id);
    if (index == -1)
    {
        cout << "Error: no record with ID " << id << " was found.\n";
        return;
    }

    cout << "\nRecord to be deleted:\n";
    displayRecordRow(&records[index]);

    if (!readYesNo("Are you sure you want to delete this record?"))
    {
        cout << "Delete cancelled. The record was kept.\n";
        return;
    }

    vector<EWasteRecord> backup = records;
    records.erase(records.begin() + index);

    if (saveRecords(records, filename))
    {
        cout << "Record with ID " << id << " has been deleted.\n";
    }
    else
    {
        records = backup;             // undo if the file was not saved
        cout << "Failed to delete the record!\n";
    }
}