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


// Purpose: Increase array capacity, preserving existing records.
bool ensureCapacity(EWasteRecord *&records, int &capacity, int count)
{
    if (count < capacity)
    {
        return true;
    }

    int maximum = numeric_limits<int>::max();
    if (capacity == maximum)
    {
        return false;
    }

    int newCapacity;
    if (capacity == 0)
    {
        newCapacity = INITIAL_CAPACITY;
    }
    else if (capacity > maximum / 2)
    {
        newCapacity = maximum;
    }
    else
    {
        newCapacity = capacity * 2;
    }

    EWasteRecord *expanded = nullptr;
    try
    {
        expanded = new EWasteRecord[newCapacity];
        for (int i = 0; i < count; i++)
        {
            expanded[i] = records[i];
        }
    }
    catch (const bad_alloc&)
    {
        delete[] expanded;
        return false;
    }

    delete[] records;
    records = expanded;
    capacity = newCapacity;
    return true;
}
