// candy_manager.cpp
// D. Singletary
// 11/20/24
// manage a persistent candy list

// TODO: add your ID header here
// Nathaniel Retherford
// 12/13/26
// Complete candy searching and save the list in a formatted file.

#include <iostream>
#include <vector>
#include <fstream> // For file I/O
#include <iomanip> // For formatting output
#include <algorithm> // algorithms for manipulating containers

using namespace std;

// Function prototypes
void addCandy(vector<string>& candies);
void displayCandies(const vector<string>& candies);
void searchCandy(const vector<string>& candies);
void removeCandy(vector<string>& candies);
void saveToFile(const vector<string>& candies);

int main() {
    vector<string> candies;
    int choice;

    do {
        // Display menu
        cout << "\nFavorite Candies Manager\n";
        cout << "1. Add a favorite candy\n";
        cout << "2. Display all candies\n";
        cout << "3. Search for a candy\n";
        cout << "4. Remove a candy\n";
        cout << "5. Exit (Save to file)\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // To consume newline left in the buffer

        switch (choice) {
            case 1:
                addCandy(candies);
                break;
            case 2:
                displayCandies(candies);
                break;
            case 3:
                searchCandy(candies);
                break;
            case 4:
                removeCandy(candies);
                break;
            case 5:
                saveToFile(candies);
                cout << "Exiting the program. Data saved to 'candies.txt'.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

// Function to add a candy
void addCandy(vector<string>& candies) {
    string candy;
    cout << "Enter the name of your favorite candy to add: ";
    getline(cin, candy);
    candies.push_back(candy);
    cout << "Candy added successfully.\n";
}

// Function to display all candies
void displayCandies(const vector<string>& candies) {
    if (candies.empty()) {
        cout << "No candies to display.\n";
        return;
    }
    cout << "Favorite Candies: ";
    for (const string& candy : candies) {
        cout << candy << " ";
    }
    cout << endl;
}

// Function to search for a candy
void searchCandy(const vector<string>& candies) {
    if (candies.empty()) {
        cout << "No candies to search.\n";
        return;
    }
    string candyToSearch;

    cout << "Enter the name of the candy to search for: ";
    getline(cin, candyToSearch);

    auto it = find(candies.begin(), candies.end(), candyToSearch);

    if (it != candies.end()) {
        cout << candyToSearch << " is in your list of favorite candies.\n";
    } else {
        cout << candyToSearch << " is not in your list.\n";
    }
}

// Function to remove a candy by name
void removeCandy(vector<string>& candies) {
    if (candies.empty()) {
        cout << "No candies to remove.\n";
        return;
    }

    string candyToRemove;
    cout << "Enter the name of the candy to remove: ";
    getline(cin, candyToRemove);

    auto it = remove(candies.begin(), candies.end(), candyToRemove);
    if (it != candies.end()) {
        candies.erase(it, candies.end());
        cout << "Candy removed successfully.\n";
    } else {
        cout << "Candy not found in the list.\n";
    }
}

// Function to save candies to a file with fixed-width formatting
void saveToFile(const vector<string>& candies) {

    ofstream outFile("candies.txt");

    if (!outFile) {
        cerr << "Error opening candies.txt.\n";
        return;
    }

    outFile << left << setw(10) << "Record #" << setw(15) << "Candy Name"
            << endl;
    outFile << string(25, '-') << endl;

    for (size_t i = 0; i < candies.size(); ++i) {
        outFile << left << setw(10) << i + 1 << setw(15) << candies[i]
                << endl;
    }

    outFile.close();
    cout << "Candies saved to 'candies.txt'.\n";
}
