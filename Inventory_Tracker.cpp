// CSCI 271 - Inventory Tracker
// Team: Google founders
// Members: Eris Vokshi, Ammar Ahmad, Robert Lopez, Steven Jimenez
// Date: December 2, 2026
// AI assistance: ChatGPT & Claude assisted in integrating each member's individual submission into 1 program,
// and aided in debugging.

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <cctype>
using namespace std;

// Sensible upper limits for stock quantities and unit prices.
const int MAX_QUANTITY = 1000000;
const double MAX_PRICE = 1000000.00;

// Function declarations for functions called before their definitions.
int readValidInt(int min, int max);
double readValidPrice();
int findByName(const vector<string>& names, const string& target);



// ---------------------------------------------------
// ERIS - Adding and updating inventory items
// ---------------------------------------------------

// Validates and adds a new item to all three parallel vectors.
void addItem(vector<string>& names, vector<int>& qty, vector<double>& prices) {
    string itemName;
    bool validName = false;

    do {
        validName = false;
        cout << "Enter item name: ";
        if (!getline(cin, itemName)) {
            return;
        }

        for (int i = 0; i < static_cast<int>(itemName.length()); i++) {
            if (!isspace(static_cast<unsigned char>(itemName[i]))) {
                validName = true;
            }
        }

        if (validName == false) {
            cout << "Invalid item name!" << endl;
        }
    } while (validName == false || itemName.empty());

    // Use Ammar's shared validation functions to avoid repeating input code.
    cout << "Enter item quantity: ";
    int itemQuantity = readValidInt(0, MAX_QUANTITY);
    if (itemQuantity < 0) {
        return;
    }

    cout << "Enter item price: ";
    double itemPrice = readValidPrice();
    if (itemPrice < 0) {
        return;
    }

    names.push_back(itemName);
    qty.push_back(itemQuantity);
    prices.push_back(itemPrice);

    cout << "Item added successfully." << endl;
}

// Finds an existing item and updates either its quantity or price.
void updateItem(vector<string>& names, vector<int>& qty, vector<double>& prices) {
    if (names.empty()) {
        cout << "No inventory items." << endl;
        return;
    }

    string searchName;
    bool validSearchName = false;

    do {
        validSearchName = false;
        cout << "Which item would you like to update?: ";
        if (!getline(cin, searchName)) {
            return;
        }

        for (int i = 0; i < static_cast<int>(searchName.length()); i++) {
            if (!isspace(static_cast<unsigned char>(searchName[i]))) {
                validSearchName = true;
            }
        }

        if (validSearchName == false) {
            cout << "Invalid item name!" << endl;
        }
    } while (validSearchName == false);

    // Robert's linear search replaces the temporary index of zero.
    int itemIndex = findByName(names, searchName);
    if (itemIndex == -1) {
        cout << "Item not found!" << endl;
        return;
    }

    cout << "1. Update Quantity" << endl
         << "2. Update Price" << endl
         << "Enter choice: ";
    int updateChoice = readValidInt(1, 2);

    if (updateChoice == 1) {
        cout << "What is the updated quantity?: ";
        int newQuantity = readValidInt(0, MAX_QUANTITY);
        if (newQuantity < 0) {
            return;
        }
        qty[itemIndex] = newQuantity;
    }
    else if (updateChoice == 2) {
        cout << "What is the updated price?: ";
        double newPrice = readValidPrice();
        if (newPrice < 0) {
            return;
        }
        prices[itemIndex] = newPrice;
    }
    else {
        return;
    }

    cout << "Item updated successfully." << endl;
}



// ---------------------------------------------------
// ROBERT - Linear search and bubble sort
// ---------------------------------------------------

// Each pointer receives the address of a vector element, so dereferencing
// it changes the original value. Swap all three fields together to keep
// each item name, quantity and price associated with the correct record.
void swapRecords(string* aName, string* bName,
                 int* aQty, int* bQty,
                 double* aPrice, double* bPrice) {
    string tempName = *aName;
    *aName = *bName;
    *bName = tempName;

    int tempQty = *aQty;
    *aQty = *bQty;
    *bQty = tempQty;

    double tempPrice = *aPrice;
    *aPrice = *bPrice;
    *bPrice = tempPrice;
}

// Linear search: returns the first matching index, or -1 if not found.
int findByName(const vector<string>& names, const string& target) {
    for (int i = 0; i < static_cast<int>(names.size()); i++) {
        if (names[i] == target) {
            return i;
        }
    }

    return -1;
}

// Bubble-sorts complete records by quantity, in the chosen direction.
void sortByQuantity(vector<string>& names,
                    vector<int>& qty,
                    vector<double>& prices,
                    bool ascending) {
    if (qty.empty()) {
        cout << "No inventory items." << endl;
        return;
    }

    int size = static_cast<int>(qty.size());
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if ((ascending && qty[j] > qty[j + 1]) ||
                (!ascending && qty[j] < qty[j + 1])) {
                swapRecords(&names[j], &names[j + 1],
                            &qty[j], &qty[j + 1],
                            &prices[j], &prices[j + 1]);
            }
        }
    }

    cout << "Inventory sorted successfully." << endl;
}



// ---------------------------------------------------
// STEVEN - Statistics and file input/output
// ---------------------------------------------------

// Displays total, average, highest, lowest and count below a threshold.
void showStatistics(const vector<int>& qty) {
    if (qty.empty()) {
        cout << "Inventory is empty!" << endl;
        return;
    }

    long long total = 0;
    int highest = qty[0];
    int lowest = qty[0];

    for (int i = 0; i < static_cast<int>(qty.size()); i++) {
        total += qty[i];

        if (qty[i] > highest) {
            highest = qty[i];
        }

        if (qty[i] < lowest) {
            lowest = qty[i];
        }
    }

    // Calculate the average quantity.
    double average = static_cast<double>(total) / qty.size();

    // Ask the user to enter a quantity threshold.
    cout << "Enter quantity threshold: ";
    int threshold = readValidInt(0, MAX_QUANTITY);
    if (threshold < 0) {
        return;
    }

    int count = 0;

    // Count the items whose quantities fall below the threshold.
    for (int i = 0; i < static_cast<int>(qty.size()); i++) {
        if (qty[i] < threshold) {
            count++;
        }
    }

    cout << "\nInventory Statistics" << endl;
    cout << "Total Quantity: " << total << endl;
    cout << "Average Quantity: " << average << endl;
    cout << "Highest Quantity: " << highest << endl;
    cout << "Lowest Quantity: " << lowest << endl;
    cout << "Items Below Threshold: " << count << endl;
}

// Loads saved records. Each record occupies two lines:
// item name on the first line, quantity and unit price on the second.
bool loadFromFile(const string& file,
                  vector<string>& names,
                  vector<int>& qty,
                  vector<double>& prices) {
    ifstream inFile(file);

    if (!inFile.is_open()) {
        cout << "No saved inventory found or file could not be opened." << endl;
        return false;
    }

    // Clear the vectors to avoid duplicate loading.
    names.clear();
    qty.clear();
    prices.clear();

    string itemName;
    string remaining;
    int itemQuantity;
    double itemPrice;
    bool validFile = true;

    while (getline(inFile, itemName)) {
        // Check that there is a quantity and price line after the name.
        inFile.peek();
        if (inFile.eof()) {
            validFile = false;
            cout << "Incomplete saved record skipped." << endl;
            break;
        }

        // Remove the carriage return if the file came from Windows.
        if (!itemName.empty() && itemName.back() == '\r') {
            itemName.pop_back();
        }

        // Read the numbers using normal file input, without crossing a newline.
        while (inFile.peek() == ' ' || inFile.peek() == '\t') {
            inFile.ignore();
        }
        bool validNumbers = inFile.peek() != '\n' && inFile.peek() != '\r'
                         && (inFile >> itemQuantity);

        if (validNumbers) {
            // There must be a space between the quantity and the price.
            validNumbers = inFile.peek() == ' ' || inFile.peek() == '\t';
            while (inFile.peek() == ' ' || inFile.peek() == '\t') {
                inFile.ignore();
            }
            if (validNumbers) {
                validNumbers = inFile.peek() != '\n' && inFile.peek() != '\r'
                            && (inFile >> itemPrice);
            }
        }

        if (inFile.bad()) {
            validFile = false;
            break;
        }

        // Clear a failed read and remove the rest of this line.
        if (inFile.fail()) {
            inFile.clear();
        }
        getline(inFile, remaining);

        if (!validNumbers ||
            itemName.find_first_not_of(" \t\r\n\v\f") == string::npos ||
            remaining.find_first_not_of(" \t\r\v\f") != string::npos ||
            itemQuantity < 0 || itemQuantity > MAX_QUANTITY ||
            !(itemPrice >= 0 && itemPrice <= MAX_PRICE)) {
            validFile = false;
            cout << "Invalid saved record skipped." << endl;
            continue;
        }

        names.push_back(itemName);
        qty.push_back(itemQuantity);
        prices.push_back(itemPrice);
    }

    if (inFile.bad()) {
        validFile = false;
    }

    inFile.close();

    if (validFile) {
        cout << "Inventory loaded successfully!" << endl;
    }
    else {
        cout << "Inventory loaded with errors; valid records retained." << endl;
    }

    return validFile;
}

// Saves every record using the same two-line format read by loadFromFile.
bool saveToFile(const string& file,
                const vector<string>& names,
                const vector<int>& qty,
                const vector<double>& prices) {
    ofstream outFile(file);

    if (!outFile.is_open()) {
        cout << "Unable to open file!" << endl;
        return false;
    }

    // Preserve the stored double values when writing prices.
    outFile.precision(17);

    for (int i = 0; i < static_cast<int>(names.size()); i++) {
        outFile << names[i] << endl;
        outFile << qty[i] << " " << prices[i] << endl;
    }

    outFile.close();

    if (outFile.fail()) {
        cout << "Unable to save inventory!" << endl;
        return false;
    }

    cout << "Inventory saved successfully!" << endl;
    return true;
}



// ---------------------------------------------------
// AMMAR - Menu, input validation, display and deletion
// ---------------------------------------------------

// Displays the seven options specified in Milestone 2.
void showMenu() {
    cout << "\n===== Inventory Tracker =====" << endl;
    cout << "1. Add Item" << endl;
    cout << "2. Display All Items" << endl;
    cout << "3. Search by Name" << endl;
    cout << "4. Update/Delete Item" << endl;
    cout << "5. Sort Inventory" << endl;
    cout << "6. Show Statistics" << endl;
    cout << "7. Exit" << endl;
    cout << "Enter choice: ";
}

// Re-prompts until one whole number in the given range is entered.
// getline removes leftover characters so the next input starts on a new line.
// Returns -1 if input ends; all valid ranges here are nonnegative.
int readValidInt(int min, int max) {
    int number;
    string remaining;

    while (true) {
        // Do not skip over an empty input line.
        while (cin.peek() == ' ' || cin.peek() == '\t') {
            cin.ignore();
        }
        if (cin.peek() == '\n' || cin.peek() == '\r') {
            getline(cin, remaining);
        }
        else {
            cin >> number;

            if (cin.fail()) {
                if (cin.eof()) {
                    return -1;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                // Reject extra characters after the number, such as 5abc or 2.5.
                getline(cin, remaining);
                bool valid = true;
                for (int i = 0; i < static_cast<int>(remaining.length()); i++) {
                    if (!isspace(static_cast<unsigned char>(remaining[i]))) {
                        valid = false;
                    }
                }
                if (valid && number >= min && number <= max) {
                    return number;
                }
            }
        }

        cout << "Invalid input. Enter a whole number from " << min
             << " to " << max << ": ";
    }
}

// Re-prompts for a nonnegative price within the allowed range.
double readValidPrice() {
    double price;
    string remaining;

    while (true) {
        while (cin.peek() == ' ' || cin.peek() == '\t') {
            cin.ignore();
        }
        if (cin.peek() == '\n' || cin.peek() == '\r') {
            getline(cin, remaining);
        }
        else {
            cin >> price;

            if (cin.fail()) {
                if (cin.eof()) {
                    return -1;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                getline(cin, remaining);
                bool valid = true;
                for (int i = 0; i < static_cast<int>(remaining.length()); i++) {
                    if (!isspace(static_cast<unsigned char>(remaining[i]))) {
                        valid = false;
                    }
                }
                if (valid && price >= 0 && price <= MAX_PRICE) {
                    return price;
                }
            }
        }

        cout << "Invalid price. Enter a number from 0 to "
             << MAX_PRICE << ": ";
    }
}

// Prints the three parallel vectors in aligned columns.
void displayItems(const vector<string>& names,
                  const vector<int>& qty,
                  const vector<double>& prices) {
    if (names.empty()) {
        cout << "No inventory items." << endl;
        return;
    }

    int nameWidth = 20;
    for (int i = 0; i < static_cast<int>(names.size()); i++) {
        if (static_cast<int>(names[i].length()) + 2 > nameWidth) {
            nameWidth = static_cast<int>(names[i].length()) + 2;
        }
    }

    // Add spaces so the columns line up, even with different name lengths.
    cout << "\nItem Name" << string(nameWidth - 9, ' ')
         << "Quantity    Price ($)" << endl;

    for (int i = 0; i < static_cast<int>(names.size()); i++) {
        cout << names[i] << string(nameWidth - names[i].length(), ' ')
             << qty[i] << string(12 - to_string(qty[i]).length(), ' ')
             << "$" << prices[i] << endl;
    }
}

// Finds an item, shifts all three vectors together and removes the last entries.
void deleteItem(vector<string>& names,
                vector<int>& qty,
                vector<double>& prices) {
    if (names.empty()) {
        cout << "No inventory items." << endl;
        return;
    }

    string target;
    cout << "Enter item name to delete: ";
    if (!getline(cin, target)) {
        return;
    }

    int index = findByName(names, target);

    if (index == -1) {
        cout << "Item not found." << endl;
        return;
    }

    for (int i = index; i < static_cast<int>(names.size()) - 1; i++) {
        names[i] = names[i + 1];
        qty[i] = qty[i + 1];
        prices[i] = prices[i + 1];
    }

    names.pop_back();
    qty.pop_back();
    prices.pop_back();

    cout << "Item deleted successfully." << endl;
}


// Main menu integration (assembled from the team's Milestone 2 design).
// Creates the three planned vectors and connects every menu option.
int main() {
    vector<string> itemNames;
    vector<int> quantities;
    vector<double> prices;
    const string filename = "inventory.txt";

    loadFromFile(filename, itemNames, quantities, prices);

    while (true) {
        showMenu();
        int choice = readValidInt(1, 7);

        if (choice == 1) {
            addItem(itemNames, quantities, prices);
        }
        else if (choice == 2) {
            displayItems(itemNames, quantities, prices);
        }
        else if (choice == 3) {
            string target;
            do {
                cout << "Enter item name to search: ";
                if (!getline(cin, target)) {
                    break;
                }
                if (target.find_first_not_of(" \t\r\n\v\f") == string::npos) {
                    cout << "Invalid item name!" << endl;
                }
            } while (target.find_first_not_of(" \t\r\n\v\f") == string::npos);

            if (cin) {
                int index = findByName(itemNames, target);
                if (index == -1) {
                    cout << "Item not found." << endl;
                }
                else {
                    cout << "Item found at index " << index
                         << " (position " << index + 1 << ")." << endl;
                }
            }
        }
        else if (choice == 4) {
            cout << "1. Update Item\n2. Delete Item\nEnter choice: ";
            int action = readValidInt(1, 2);
            if (action == 1) {
                updateItem(itemNames, quantities, prices);
            }
            else if (action == 2) {
                deleteItem(itemNames, quantities, prices);
            }
        }
        else if (choice == 5) {
            if (itemNames.empty()) {
                cout << "No inventory items." << endl;
            }
            else {
                cout << "1. Ascending\n2. Descending\nEnter sort order: ";
                int order = readValidInt(1, 2);
                if (order == 1 || order == 2) {
                    sortByQuantity(itemNames, quantities, prices, order == 1);
                }
            }
        }
        else if (choice == 6) {
            showStatistics(quantities);
        }
        else if (choice == 7 || choice == -1) {
            // Save on exit. A failed save returns to the menu for a retry.
            if (saveToFile(filename, itemNames, quantities, prices)) {
                return 0;
            }
            if (choice == -1) {
                return 1;
            }
            cout << "Save failed. Return to the menu to retry." << endl;
        }
    }
}