// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Reading records from / writing records to the data file.
//              One record per line:  id|itemName|weight|status
// ============================================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "ewaste.h"

string getDataFilename(int argc, char **argv)
{
    if (argc > 1)
    {
        return string(argv[1]);   // argv[1] = 1st argument after program name
    }
    return string(DEFAULT_DATA_FILE);
}

// Split one line into a record. Returns false if the line is invalid.
// Split one line into a record. Returns false if the line is invalid.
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

    istringstream weightStream(field[2]);
    char extra;
    if (!(weightStream >> rec->weight) || rec->weight <= 0.0 || (weightStream >> extra))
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

    rec->id               = field[0];
    rec->itemName         = field[1];
    rec->status           = field[3];
    rec->collectionStatus = field[4];
    return true;
}

vector<EWasteRecord> loadRecords(const string &filename)
{
    vector<EWasteRecord> records;
    ifstream inFile(filename.c_str());

    if (!inFile)
    {
        cout << "Note: data file '" << filename
             << "' not found. Starting with an empty record list.\n";
        return records;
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
            records.push_back(temp);
        }
        else
        {
            cout << "Warning: line " << lineNo
                 << " in the data file is invalid and was skipped.\n";
        }
    }

    inFile.close();
    cout << records.size() << " record(s) loaded from '" << filename << "'.\n";
    return records;
}

bool saveRecords(const vector<EWasteRecord> &records, const string &filename)
{
    ofstream outFile(filename.c_str());

    if (!outFile)
    {
        cout << "Error: cannot write to file '" << filename << "'.\n";
        return false;
    }

    outFile << setprecision(15);
    for (size_t i = 0; i < records.size(); i++)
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