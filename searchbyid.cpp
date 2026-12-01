// programmer:Luqman Hadi
//function: to search specific item using its only id

#include <iostream>
#include "ewaste.hpp"

using namespace std;

void searchRecordUI(const vector<EWasteRecord>& records)
{
    cout << "\n--- SEARCH RECORD BY ID ---\n";

    if (records.empty())
    {
        cout << "No records available to search.\n";
        return;
    }

    while (true)
    {
        string id = getNonEmptyInput("Enter E-Waste ID (or 0 to return to menu): ");
        if (id == "0")
        {
            break;
        }

        int index = searchRecordByID(records, id);
        if (index != -1)
        {
            cout << "\nItem Found!\n";
            displayRecordRow(&records[index]);
        }
        else
        {
            cout << "Item with ID '" << id << "' not found. Please try again.\n";
        }
    }
}