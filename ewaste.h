// ============================================================================
// Programmer : CHAN ZI XUAN
// Matric No. : 26104264
// Purpose    : Shared record structure and function declarations.
// ============================================================================

#ifndef EWASTE_H
#define EWASTE_H

#include <string>
using namespace std;      

#define DEFAULT_DATA_FILE "ewaste.txt"

const char FIELD_DELIMITER = '|';
const int INITIAL_CAPACITY = 16; // Starting capacity, not a record limit.  
const double MAX_WEIGHT = 1000.0;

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
int loadRecords(EWasteRecord *&records, int &capacity, const string& filename);
bool                 saveRecords(const EWasteRecord records[], int count,
                                 const string& filename);

// ---------------- input.cpp ----------------
bool readYesNo(const string& prompt);

// ---------------- display.cpp ----------------
void displayWelcome();
void displayRecordRow(const EWasteRecord *rec);
void displayGoodbye();

// ---------------- record.cpp ----------------
// CHANGED: Expand the dynamic array when needed.
bool ensureCapacity(EWasteRecord *&records, int &capacity, int count);
int searchRecordByID(const EWasteRecord records[], int count, const string& id);

// ---------------- update_status.cpp ----------------
void updateRecyclingStatus(EWasteRecord records[], int count, const string& filename);

// ---------------- delete_record.cpp ----------------
void deleteRecord(EWasteRecord records[], int *count, const string& filename);

// ---------------- weight_calculation.cpp ----------------
double calculateTotalWeight(const EWasteRecord records[], int count);
double calculateCollectedWeight(const EWasteRecord records[], int count);
void   displayTotalWeight(const EWasteRecord records[], int count);

// ---------------- calculate.cpp ----------------
double calculateRecycledWeight(const EWasteRecord records[], int count);
void displayRecycledWeight(const EWasteRecord records[], int count);

// ---------------- other members' files ----------------
bool   isValidText(const string& value);
string getNonEmptyInput(const string& prompt);                      
int    getMenuChoice(int minimum, int maximum);                    
int    runProgram(const string& filename);                         
void   generateRecyclingReport(const EWasteRecord records[], int count);
void   generateSummaryReport(const EWasteRecord records[], int count);

//Luqman Custamization

void searchRecordUI(const EWasteRecord records[], int count);
void updateCollectionStatus(EWasteRecord records[], int count, const string& filename);

#endif
