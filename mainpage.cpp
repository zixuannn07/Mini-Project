#include <iostream>
#include <sstream>
#include <cstdlib>
#include "ewaste.hpp"

using namespace std;

// ============================================================================
// programmer: Tan Ee Joe
// Purpose: Reject empty or whitespace-only text and the file delimiter.
// ============================================================================

bool isValidText(const string& value)
{
    bool hasText = false;
    for (int i = 0; i < static_cast<int>(value.length()); i++)
    {
        if (value[i] == FIELD_DELIMITER)
        {
            return false;
        }
        if (value[i] != ' ' && value[i] != '\t' &&
            value[i] != '\r' && value[i] != '\n')
        {
            hasText = true;
        }
    }
    return hasText;
}

// Programmer: Tan Ee Joe
// Purpose: Read and validate non-empty user text.
string getNonEmptyInput(const string& prompt)
{
    string value;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, value))
        {
            cout << "\nInput closed. Exiting program.\n";
            exit(0);
        }
        if (isValidText(value))
        {
            return value;
        }
        cout << "Invalid input! Please try again." << endl;
    }
}

// Programmer: Tan Ee Joe
// Purpose: Obtain a valid menu choice using stringstream.
int getMenuChoice(int minimum, int maximum)
{
    int choice;
    string input;
    char extra;

    while (true)
    {
        cout << "Enter your choice: ";

        if (!getline(cin, input))
        {
            exit(0);
        }

        stringstream stream(input);

        if (stream >> choice &&
            !(stream >> extra) &&
            choice >= minimum &&
            choice <= maximum)
        {
            return choice;
        }

        cout << "Invalid choice! Please try again." << endl;
    }
}

// Programmer: Tan Ee Joe
// Purpose: Load records and control the main menu.
int runProgram(const string& filename)
{
    int choice;

   
    EWasteRecord *records = nullptr;
    int capacity = 0;
    int count = loadRecords(records, capacity, filename);
    if (count < 0)
    {
        delete[] records;
        return 1;
    }

    do
    {
        cout << "\n===== E-WASTE TRACK =====" << endl;

        cout << "1. Register E-Waste" << endl;
        cout << "2. View E-Waste Records" << endl;
        cout << "3. Search Records" << endl;
        cout << "4. Update Collection Status" << endl;
        cout << "5. Update Recycling Status" << endl;
        cout << "6. Delete Records" << endl;
        cout << "7. Calculate Registered and Collected Weight" << endl;
        cout << "8. Calculate Recycled Weight" << endl;
        cout << "9. Generate Recycling Report" << endl;
        cout << "10. Generate Report Summary" << endl;
        cout << "0. Exit Program" << endl;

        choice = getMenuChoice(0, 10);

        switch (choice)
        {
            case 1:
                registerEWaste(records, count, capacity, filename);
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
                deleteRecord(records, &count, filename);
                 break;

            case 7:
                displayTotalWeight(records, count);
                break;

            case 8:
                displayRecycledWeight(records, count);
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

       delete[] records;
    return 0;
}

