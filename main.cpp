// ============================================================================
// Programmer : CHAN ZI XUAN
// Purpose    : Program entry point.
// ============================================================================
#include "ewaste.hpp"

int main(int argc, char **argv)
{
    string filename = getDataFilename(argc, argv);

    displayWelcome();
    runProgram(filename);        // menu loop in mainpage.cpp
    displayGoodbye();

    return 0;
}