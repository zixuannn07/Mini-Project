// ============================================================================
// Programmer : CHAN ZI XUAN
// Matric No. : 26104264
// Purpose    : Delete Records (remove wrong/unwanted records)
// ============================================================================
#include <iostream>
#include "ewaste.hpp"

void deleteRecord(EWasteRecord records[], int *count, const string& filename)
{
    cout << "\n--- DELETE RECORD ---\n";

    if (*count == 0)
    {
        cout << "There are no records to delete.\n";
        return;
    }

    viewRecords(records, *count);

    string id = getNonEmptyInput("Enter the ID of the record to delete (0 to cancel): ");
    if (id == "0")
    {
        cout << "Delete cancelled.\n";
        return;
    }

    int index = searchRecordByID(records, *count, id);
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

    EWasteRecord removed = records[index];     
    for (int i = index; i < *count - 1; i++)   
    {
        records[i] = records[i + 1];
    }
    (*count)--;

    if (saveRecords(records, *count, filename))
    {
        cout << "Record with ID " << id << " has been deleted.\n";
    }
    else
    {
        for (int i = *count; i > index; i--)
        {
            records[i] = records[i - 1];
        }
        records[index] = removed;
        (*count)++;
        cout << "Failed to delete the record!\n";
    }
}
