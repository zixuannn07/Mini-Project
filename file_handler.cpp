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
#include <cstdio>
#include <cerrno>
#include <limits>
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

    if (!lineStream.eof() ||
        field[0] == "0" ||
        !isValidText(field[0]) ||
        !isValidText(field[1]))
    {
        return false;
    }

    istringstream weightStream(field[2]);
    char extra;
    if (!(weightStream >> rec->weight) || !isfinite(rec->weight) || rec->weight <= 0.0 || rec->weight > MAX_WEIGHT || (weightStream >> extra))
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

// CHANGED: Original module programmer: CHAN ZI XUAN
// Purpose: Load the file into a growing array. Return -1 on errors.
int loadRecords(EWasteRecord *&records, int &capacity, const string& filename)
{
    int count = 0;

    // A remaining backup may indicate an interrupted save; do not overwrite it.
    ifstream backup((filename + ".bak").c_str());
    if (backup)
    {
        cout << "Error: backup file exists. Inspect and recover it before continuing.\n";
        return -1;
    }

    errno = 0;
    ifstream inFile(filename.c_str());
    int openError = errno;
    if (!inFile)
    {
        if (openError == ENOENT)
        {
            cout << "Note: data file not found. Starting with an empty record list.\n";
            return count;
        }
        cout << "Error: cannot open the data file. No changes made.\n";
        return -1;
    }

    string line;
    int lineNo = 0;
    while (getline(inFile, line))
    {
        lineNo++;
        // Accept Windows CRLF as well as Unix LF files.
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        EWasteRecord temp;
        if (!parseRecord(line, &temp))
        {
            cout << "Error: invalid record on line " << lineNo
                 << ". No changes made.\n";
            return -1;
        }
        if (searchRecordByID(records, count, temp.id) != -1)
        {
            cout << "Error: duplicate ID on line " << lineNo
                 << ". No changes made.\n";
            return -1;
        }
        if (!ensureCapacity(records, capacity, count))
        {
            cout << "Error: not enough memory to load all records. No changes made.\n";
            return -1;
        }
        records[count] = temp;
        count++;
    }
    if (inFile.bad() || !inFile.eof())
    {
        cout << "Error reading data file. No changes made.\n";
        return -1;
    }
    inFile.close();
    cout << count << " record(s) loaded from '" << filename << "'.\n";
    return count;
}

// programmer: CHAN ZI XUAN
// Purpose: Write to a temporary file before replacing the data file.
// Assumes a regular local file and one program instance at a time.
bool saveRecords(const EWasteRecord records[], int count, const string& filename)
{
    string temporary = filename + ".tmp";
    string backup = filename + ".bak";
    ifstream oldBackup(backup.c_str());
    if (oldBackup)
    {
        cout << "Error: backup file exists. Recover it before saving.\n";
        return false;
    }

    ofstream outFile(temporary.c_str());
    if (!outFile)
    {
        cout << "Error: cannot create the temporary data file.\n";
        return false;
    }
    outFile << setprecision(numeric_limits<double>::max_digits10);
    for (int i = 0; i < count; i++)
    {
        outFile << records[i].id << FIELD_DELIMITER
                << records[i].itemName << FIELD_DELIMITER
                << records[i].weight << FIELD_DELIMITER
                << records[i].status << FIELD_DELIMITER
                << records[i].collectionStatus << "\n";
    }
    outFile.close();
    if (outFile.fail())
    {
        remove(temporary.c_str());
        cout << "Error: temporary file writing failed. Original file kept.\n";
        return false;
    }

    // Move the existing file aside first (works with Windows rename semantics).
    bool hasBackup = (rename(filename.c_str(), backup.c_str()) == 0);
    int renameError = errno;
    if (!hasBackup && renameError != ENOENT)
    {
        remove(temporary.c_str());
        cout << "Error: cannot back up the original file.\n";
        return false;
    }
    if (rename(temporary.c_str(), filename.c_str()) != 0)
    {
        if (hasBackup && rename(backup.c_str(), filename.c_str()) != 0)
        {
            cout << "Error: restore the original data from " << backup << ".\n";
        }
        remove(temporary.c_str());
        cout << "Error: cannot install the updated data file.\n";
        return false;
    }
    if (hasBackup && remove(backup.c_str()) != 0)
    {
        cout << "Warning: new file saved, but the backup could not be removed.\n";
    }
    return true;
}
