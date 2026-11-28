// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Find a record by ID.
// ============================================================================
#include "ewaste.h"

// Returns the position of the record, or -1 if not found.
int searchRecordByID(const vector<EWasteRecord>& records, const string& id)
{
    for (size_t i = 0; i < records.size(); i++)
    {
        if (records[i].id == id)
        {
           return static_cast<int>(i);
        }
    }
    return -1;
}