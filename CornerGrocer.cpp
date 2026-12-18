#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

/**
 * Class: GroceryTracker
 * Purpose: Reads daily purchase records from an input file, tracks item
 *          frequencies using a map, creates a backup data file, and
 *          provides reporting options (search, numeric list, histogram).
 */
class GroceryTracker {
private:
    map<string, int> itemFrequency;  // Stores item names and their purchase counts
    string inputFileName;            // Name of the source input file
    string backupFileName;           // Name of the backup output file

    // Helper function to convert a string to lowercase for case-insensitive search
    string toLowerCase(const string& str) const {
        string lowerStr = str;
        transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(),
            [](unsigned char c) { return tolower(c); });
        return lowerStr;
    }

    // Reads the input file and populates the itemFrequency map
    bool loadInputFile() {
        ifstream inFile(inputFileName);
        if (!inFile.is_open()) {
            cerr << "Error: Could not open input file '" << inputFileName << "'." << endl;
            return false;
        }

        string item;
        while (inFile >> item) {
            itemFrequency[item]++;  // Increment count (auto-initializes to 0 if new)
        }

        inFile.close();
        return true;
    }

    // Writes all accumulated item frequencies to frequency.dat for backup
    void createBackupFile() const {
        ofstream outFile(backupFileName);
        if (!outFile.is_open()) {
            cerr << "Error: Could not create backup file '" << backupFileName << "'." << endl;
            return;
        }

        for (const auto& pair : itemFrequency) {
            outFile << pair.first << " " << pair.second << endl;
        }

        outFile.close();
    }

public:
    // Constructor: Automatically loads data and creates the backup file on startup
    GroceryTracker(const string& inputFile, const string& backupFile)
        : inputFileName(inputFile), backupFileName(backupFile) {
        if (loadInputFile()) {
            createBackupFile();
        }
    }

    // Menu Option 1: Return the frequency of a specific item (case-insensitive)
    int getItemFrequency(const string& searchItem) const {
        string target = toLowerCase(searchItem);

        for (const auto& pair : itemFrequency) {
            if (toLowerCase(pair.first) == target) {
                return pair.second;
            }
        }
        return 0;  // Item not found
    }

    // Menu Option 2: Print all items with their numeric frequencies
    void printAllFrequencies() const {
        cout << "\n--- Item Purchase Frequencies ---\n";
        for (const auto& pair : itemFrequency) {
            cout << left << setw(15) << pair.first << " " << pair.second << endl;
        }
        cout << "---------------------------------\n";
    }

    // Menu Option 3: Print a text-based histogram of item frequencies
    void printHistogram() const {
        cout << "\n--- Item Purchase Histogram ---\n";
        for (const auto& pair : itemFrequency) {
            cout << left << setw(15) << pair.first << " ";
            for (int i = 0; i < pair.second; ++i) {
                cout << "*";
            }
            cout << endl;
        }
        cout << "-------------------------------\n";
    }
};

// Displays the main menu to the user
void displayMenu() {
    cout << "\n========================================\n";
    cout << "       CORNER GROCER ITEM TRACKER       \n";
    cout << "========================================\n";
    cout << "1. Search for an item's frequency\n";
    cout << "2. Print all item frequencies\n";
    cout << "3. Print item frequency histogram\n";
    cout << "4. Exit\n";
    cout << "========================================\n";
    cout << "Enter your choice (1-4): ";
}

int main() {
    // Initialize tracker: reads input file and creates frequency.dat automatically
    GroceryTracker tracker("CS210_Project_Three_Input_File.txt", "frequency.dat");

    int userChoice = 0;

    // Main program loop until user selects Option 4 (Exit)
    while (userChoice != 4) {
        displayMenu();

        // Input validation for non-numeric or invalid menu entries
        if (!(cin >> userChoice)) {
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            cin.clear();  // Clear error flags
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard bad input
            continue;
        }

        switch (userChoice) {
        case 1: {
            string searchWord;
            cout << "Enter the item you wish to look for: ";
            cin >> searchWord;
            int count = tracker.getItemFrequency(searchWord);
            cout << searchWord << " was purchased " << count << " time(s).\n";
            break;
        }
        case 2:
            tracker.printAllFrequencies();
            break;
        case 3:
            tracker.printHistogram();
            break;
        case 4:
            cout << "Exiting Corner Grocer Item Tracker. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please select an option from 1 to 4.\n";
            break;
        }
    }

    return 0;
}