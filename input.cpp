// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Safe Yes/No keyboard input.
// ============================================================================
#include <iostream>
#include <cstdlib>
#include "ewaste.h"

// Accepts only y, Y, n or N. Returns true for Yes.
bool readYesNo(const string& prompt)
{
    while (true)
    {
        cout << prompt << " (y/n): ";

        string line;
        if (!getline(cin, line))
        {
            cout << "\nInput closed. Exiting program.\n";
            exit(0);
        }

        if (line == "y" || line == "Y")
        {
            return true;
        }
        if (line == "n" || line == "N")
        {
            return false;
        }
        cout << "  Invalid input! Please type y or n.\n";
    }
}