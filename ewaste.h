// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Shared record structure and function declarations.
// ============================================================================
#ifndef EWASTE_H
#define EWASTE_H

#include <string>
#include <vector>
using namespace std;      // the other members' headers need this

#define DEFAULT_DATA_FILE "ewaste.txt"

const char FIELD_DELIMITER = '|';

struct EWasteRecord
{
    string id;            // unique record ID
    string itemName;      // e.g. "Laptop"
    double weight;        // weight in kg
    string status;        // "Recycled" or "Not Recycled"
    string collectionStatus; // "Pending" or "Collected"
};

// ---------------- file_handler.cpp ----------------
string               getDataFilename(int argc, char **argv);
bool                 parseRecord(const string& line, EWasteRecord *rec);
vector<EWasteRecord> loadRecords(const string& filename);
bool                 saveRecords(const vector<EWasteRecord>& records,
                                 const string& filename);

// ---------------- input.cpp ----------------
bool readYesNo(const string& prompt);

// ---------------- display.cpp ----------------
void displayWelcome();
void displayRecordRow(const EWasteRecord *rec);
void displayGoodbye();

// ---------------- record.cpp ----------------
int searchRecordByID(const vector<EWasteRecord>& records, const string& id);

// ---------------- update_status.cpp ----------------
void updateRecyclingStatus(vector<EWasteRecord>& records, const string& filename);

// ---------------- delete_record.cpp ----------------
void deleteRecord(vector<EWasteRecord>& records, const string& filename);

// ---------------- weight_calculation.cpp ----------------
double calculateTotalWeight(const vector<EWasteRecord>& records);
void   displayTotalWeight(const vector<EWasteRecord>& records);

// ---------------- calculate.cpp ----------------
double calculateRecycledWeight(const vector<EWasteRecord>& records);

// ---------------- other members' files ----------------
string getNonEmptyInput(const string& prompt);                      // mainpage.cpp
int    getMenuChoice(int minimum, int maximum);                     // mainpage.cpp
void   runProgram(const string& filename);                          // mainpage.cpp
void   generateRecyclingReport(const vector<EWasteRecord>& records);
void   generateSummaryReport(const vector<EWasteRecord>& records);

//Luqman Custamization

void searchRecordUI(const vector<EWasteRecord>& records);
void updateCollectionStatus(vector<EWasteRecord>& records, const string& filename);

#endif