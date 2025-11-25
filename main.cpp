#include "Hash(p).h"
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

// Function to display a boxed menu item
void printBoxed(const string& text, int width = 50) {
    cout << "+" << string(width, '-') << "+" << endl;
    cout << "| " << left << setw(width - 4) << text << " |" << endl;
    cout << "+" << string(width, '-') << "+" << endl;
}

// Function to clear screen (cross-platform)
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    HashTable ht(20);  // Now plain class

    int choice;
    string filename;

    clearScreen();
    printBoxed("Welcome to Club & Spades Management App", 50);
    cout << endl;

    do {
        clearScreen();
        printBoxed("Club Management Menu", 50);
        cout << "| 1. Add New Member                    |" << endl;
        cout << "| 2. Search for Member                 |" << endl;
        cout << "| 3. Update Member                     |" << endl;
        cout << "| 4. Delete Member                     |" << endl;
        cout << "| 5. Save to CSV                       |" << endl;
        cout << "| 6. Load from CSV                     |" << endl;
        cout << "| 7. Display All Members               |" << endl;
        cout << "| 8. Exit                              |" << endl;
        printBoxed("", 50);  // Close box

        cout << "\nEnter your choice (1-8): ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number." << endl;
            cin.get();  // Pause
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Clear buffer

        switch (choice) {
            case 1: {
                clearScreen();
                printBoxed("Add New Member", 50);
                int id;
                string name, joinDate;
                cout << "Enter Member ID: ";
                while (!(cin >> id)) { cin.clear(); cin.ignore(); cout << "Invalid ID. Try again: "; }
                cin.ignore();
                cout << "Enter Member Name: ";
                getline(cin, name);
                cout << "Enter Join Date (YYYY-MM-DD): ";
                getline(cin, joinDate);
                ht.insertMember(id, name, joinDate);
                cout << "\nMember added successfully!" << endl;
                cin.get();  // Pause
                break;
            }
            case 2: {
                clearScreen();
                printBoxed("Search Member", 50);
                int id;
                cout << "Enter Member ID: ";
                cin >> id;
                Node found = ht.searchMember(id);
                if (found.getID() != -1) {
                    printBoxed("Member Found", 50);
                    cout << "| ID: " << found.getID() << "                  |" << endl;
                    cout << "| Name: " << found.getName() << "              |" << endl;
                    cout << "| Join Date: " << found.getJoinDate() << "     |" << endl;
                    printBoxed("", 50);
                } else {
                    printBoxed("Member Not Found", 50);
                }
                cin.get();
                break;
            }
            case 3: {
                clearScreen();
                printBoxed("Update Member", 50);
                int id;
                string newName, newJoinDate;
                cout << "Enter Member ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter new Name: ";
                getline(cin, newName);
                cout << "Enter new Join Date (YYYY-MM-DD): ";
                getline(cin, newJoinDate);
                if (ht.updateMember(id, newName, newJoinDate)) {
                    printBoxed("Member Updated Successfully", 50);
                } else {
                    printBoxed("Member Not Found", 50);
                }
                cin.get();
                break;
            }
            case 4: {
                clearScreen();
                printBoxed("Delete Member", 50);
                int id;
                cout << "Enter Member ID: ";
                cin >> id;
                if (ht.deleteMember(id)) {
                    printBoxed("Member Deleted Successfully", 50);
                } else {
                    printBoxed("Member Not Found", 50);
                }
                cin.get();
                break;
            }
            case 5: {
                clearScreen();
                printBoxed("Save to CSV", 50);
                cout << "Enter filename (e.g., club_members.csv): ";
                getline(cin, filename);
                ht.saveCSV(filename);
                cin.get();
                break;
            }
            case 6: {
                clearScreen();
                printBoxed("Load from CSV", 50);
                cout << "Enter filename (e.g., club_members.csv): ";
                getline(cin, filename);
                ht.loadCSV(filename);
                cin.get();
                break;
            }
            case 7: {
                clearScreen();
                printBoxed("All Members", 50);
                ht.displayInfo();
                cin.get();
                break;
            }
            case 8: {
                clearScreen();
                printBoxed("Thank You for Using Club & Spades!", 50);
                cout << "| Goodbye!                                |" << endl;
                printBoxed("", 50);
                return 0;
            }
            default: {
                printBoxed("Invalid Choice! Please Try Again.", 50);
                cin.get();
                break;
            }
        }
    } while (true);

    return 0;
}