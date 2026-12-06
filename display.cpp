// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Welcome, goodbye and single-record output.
// ============================================================================
#include <iostream>
#include <iomanip>
#include "ewaste.h"

void displayWelcome()
{
    cout << "=============================================\n";
    cout << "        E-WASTE TRACKING SYSTEM\n";
    cout << "=============================================\n";
}

void displayRecordRow(const EWasteRecord *rec)
{
    cout << "ID      : " << rec->id       << "\n";
    cout << "Name    : " << rec->itemName << "\n";
    cout << fixed << setprecision(2);
    cout << "Weight  : " << rec->weight   << " kg\n";
    cout << "Status  : " << rec->status   << "\n";
    cout << "Collection Status: " << rec->collectionStatus << "\n";
}

void displayGoodbye()
{
    cout << "\nThank you for using the E-Waste Tracking System. Goodbye!\n";
}