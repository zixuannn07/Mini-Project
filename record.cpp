// ============================================================================
// Programmer : CHAN ZI XUAN
// Matric No. : 26104264
// Purpose    : Find a record by ID.
// ============================================================================
#include "ewaste.h"
#include <new>
#include <limits>

int searchRecordByID(const EWasteRecord records[], int count, const string& id)
{
    for (int i = 0; i < count; i++)
    {
        if (records[i].id == id)
        {
           return i;
        }
    }
    return -1;
}

