// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Reading records from / writing records to the data file.
//              One record per line:  id|itemName|weight|status|collectionStatus
// ============================================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include "ewaste.h"

// Programmer: CHAN ZI XUAN
// Purpose: Choose the input/output file name.
string getDataFilename(int argc, char **argv)
{
    if (argc > 1)
    {
        return string(argv[1]);   // argv[1] = 1st argument after program name
    }
    return string(DEFAULT_DATA_FILE);
}

// Programmer: CHAN ZI XUAN
// Purpose: Split one line into a record; reject invalid fields.
bool parseRecord(const string &line, EWasteRecord *rec)
{
    istringstream lineStream(line);
    string field[5];

    for (int i = 0; i < 5; i++)
    {
        if (!getline(lineStream, field[i], FIELD_DELIMITER))
        {
            return false;               // fewer than 5 fields
        }
    }

    if (lineStream.peek() != char_traits<char>::eof() ||
        (!line.empty() && line.back() == FIELD_DELIMITER) ||
        field[0] == "0" ||
        field[0].find_first_not_of(" \t\r\n") == string::npos ||
        field[1].find_first_not_of(" \t\r\n") == string::npos)
    {
        return false;
    }

    istringstream weightStream(field[2]);
    char extra;
    if (!(weightStream >> rec->weight) || !isfinite(rec->weight) || rec->weight <= 0.0 || (weightStream >> extra))
    {
        return false;                   // weight is not a valid number
    }
    if (field[3] != "Recycled" && field[3] != "Not Recycled")
    {
        return false;                   // unknown recycling status
    }
    if (field[4] != "Pending" && field[4] != "Collected")
    {
        return false;                   // unknown collection status
    }

    if (field[3] == "Recycled" && field[4] != "Collected")
    {
        return false;
    }

    rec->id               = field[0];
    rec->itemName         = field[1];
    rec->status           = field[3];
    rec->collectionStatus = field[4];
    return true;
}

// Programmer: CHAN ZI XUAN
// Purpose: Load valid records into the array and return the record count.
// Returns -1 if capacity is exceeded, so the original file is not overwritten.
int loadRecords(EWasteRecord records[], int maxRecords, const string& filename)
{
    int count = 0;
    ifstream inFile(filename.c_str());

    if (!inFile)
    {
        cout << "Note: data file '" << filename
             << "' not found. Starting with an empty record list.\n";
        return count;
    }

    string line;
    int lineNo = 0;

    while (getline(inFile, line))
    {
        lineNo++;
        if (line.empty())
        {
            continue;                           // ignore blank lines
        }

        EWasteRecord temp;
        if (parseRecord(line, &temp))
        {
            if (searchRecordByID(records, count, temp.id) != -1)
            {
                cout << "Warning: duplicate ID on line " << lineNo << " was skipped.\n";
                continue;
            }
            if (count >= maxRecords)
            {
                cout << "Error: data file exceeds array capacity. No changes made.\n";
                return -1;
            }
            records[count] = temp;
            count++;
        }
        else
        {
            cout << "Warning: line " << lineNo
                 << " in the data file is invalid and was skipped.\n";
        }
    }

    if (inFile.bad())
    {
        cout << "Error reading data file. No changes made.\n";
        return -1;
    }
    inFile.close();
    cout << count << " record(s) loaded from '" << filename << "'.\n";
    return count;
}

// Programmer: CHAN ZI XUAN
// Purpose: Write all active array records to the text file.
bool saveRecords(const EWasteRecord records[], int count, const string &filename)
{
    ofstream outFile(filename.c_str());

    if (!outFile)
    {
        cout << "Error: cannot write to file '" << filename << "'.\n";
        return false;
    }

    outFile << setprecision(15);
    for (int i = 0; i < count; i++)
    {
        outFile << records[i].id               << FIELD_DELIMITER
                << records[i].itemName         << FIELD_DELIMITER
                << records[i].weight           << FIELD_DELIMITER
                << records[i].status           << FIELD_DELIMITER
                << records[i].collectionStatus << "\n";
    }

    outFile.close();
    return !outFile.fail();
}
