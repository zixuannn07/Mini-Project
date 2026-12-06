// ============================================================================
//programmer: Luqman Hadi
//function: to change the pending status to collected when the e waste are collected
// ============================================================================

#include <iostream>
#include "ewaste.hpp"

using namespace std;

void updateCollectionStatus(EWasteRecord records[], int count, const string& filename)
{
    cout << "\n--- UPDATE COLLECTION STATUS ---\n";

    if (count == 0)
    {
        cout << "No records available to update.\n";
        return;
    }

    while (true)
    {
        string id = getNonEmptyInput("Enter E-Waste ID (or 0 to return to menu): ");
        if (id == "0")
        {
            break;
        }

        int index = searchRecordByID(records, count, id);
        if (index == -1)
        {
            cout << "Item with ID '" << id << "' not found. Please try again.\n";
            continue;
        }

        EWasteRecord& rec = records[index];
        displayRecordRow(&rec);

        if (rec.collectionStatus == "Collected")
        {
            cout << "This item is already marked as Collected.\n";
            continue;
        }

        if (readYesNo("Mark this item as Collected?"))
        {
            string oldStatus = rec.collectionStatus;
            rec.collectionStatus = "Collected";

            if (saveRecords(records, count, filename))
            {
                cout << "Collection status updated to Collected.\n";
            }
            else
            {
                rec.collectionStatus = oldStatus;
                cout << "Failed to save updated collection status.\n";
            }
        }
        else
        {
            cout << "Collection status kept as " << rec.collectionStatus << ".\n";
        }
    }
}
