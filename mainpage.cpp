#include <iostream>
#include <sstream>
#include <cstdlib>
#include "ewaste.hpp"

using namespace std;

// ============================================================================
// Programmer : Tan Ee Joe
// Purpose    : Control the main menu and execute functions
// ============================================================================


void runProgram(const string& filename)
{
    int choice;

    const int MAX_RECORDS = 1000;

    EWasteRecord records[MAX_RECORDS];

    int count = loadRecords(records, MAX_RECORDS, filename);

    do
    {
        cout << "\n===== E-WASTE TRACK =====" << endl;

        cout << "1. Register E-Waste" << endl;
        cout << "2. View E-Waste Records" << endl;
        cout << "3. Search Records" << endl;
        cout << "4. Update Collection Status" << endl;
        cout << "5. Update Recycling Status" << endl;
        cout << "6. Delete Records" << endl;
        cout << "7. Calculate Total Registered Weight" << endl;
        cout << "8. Calculate Recycled Weight" << endl;
        cout << "9. Generate Recycling Report" << endl;
        cout << "10. Generate Report Summary" << endl;
        cout << "0. Exit Program" << endl;

        choice = getMenuChoice(0, 10);

        switch (choice)
        {
            case 1:
                registerEWaste(records, count, MAX_RECORDS, filename);
                break;

            case 2:
                viewRecords(records, count);
                break;

            case 3:
                searchRecordUI(records, count);
                break;

            case 4:
                updateCollectionStatus(records, count, filename);
                break;

            case 5:
                updateRecyclingStatus(records, count, filename);
                break;

            case 6:
                deleteRecord(records, count, filename);
                break;

            case 7:
                displayTotalWeight(records, count);
                break;

            case 8:
                calculateRecycledWeight(records, count);
                break;

            case 9:
                generateRecyclingReport(records, count);
                break;

            case 10:
                generateSummaryReport(records, count);
                break;

            case 0:
                cout << "Exiting program..." << endl;
                break;
        }

    } while (choice != 0);
}