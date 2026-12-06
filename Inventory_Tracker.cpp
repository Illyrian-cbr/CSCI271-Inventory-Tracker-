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

// Gets a whole number within the allowed range.
int readValidInt(int min, int max) {
	int number;                 // Stores the number entered.
	string remaining;           // Stores anything left on the input line.

	while (true) {              // Keeps asking until valid input is entered.
		cin >> number;          // Gets a number from the user.

		if (cin.fail()) {       // Checks if the input was invalid.
			if (cin.eof()) {    // Checks if input has ended.
				return -1;      // Returns -1 if there is no more input.
			}

			cin.clear();        // Clears the input error.
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Removes invalid input.
		}
		else {
			getline(cin, remaining);                        // Gets anything left on the line.

			bool valid = true;                              // Assumes the remaining input is valid.

			for (int i = 0; i < remaining.length(); i++) {  // Checks each leftover character.
				if (remaining[i] != ' ' && remaining[i] != '\t' &&
				        remaining[i] != '\r') {             // Checks for extra characters.
					valid = false;                          // Marks the input as invalid.
				}
			}

			if (valid) {                                    // Checks if there are no extra characters.
				if (number >= min) {                        // Checks the minimum allowed number.
					if (number <= max) {                    // Checks the maximum allowed number.
						return number;                      // Returns the valid number.
					}
				}
			}
		}

		cout << "Invalid input. Enter a whole number from "
		     << min << " to " << max << ": ";               // Asks again if input is invalid.
	}
}

// Gets a price within the allowed range.
double readValidPrice() {
	double price;                      // Stores the price entered.
	string remaining;                  // Stores anything left on the input line.

	while (true) {                     // Keeps asking until a valid price is entered.
		cin >> price;                  // Gets the price from the user.

		if (cin.fail()) {              // Checks if the input was invalid.
			if (cin.eof()) {           // Checks if input has ended.
				return -1;             // Returns -1 if there is no more input.
			}

			cin.clear();               // Clears the input error.
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Removes invalid input.
		}
		else {
			getline(cin, remaining);   // Gets anything left on the line.

			bool valid = true;         // Assumes the remaining input is valid.

			for (int i = 0; i < remaining.length(); i++) {  // Checks each leftover character.
				if (remaining[i] != ' ' && remaining[i] != '\t' &&
				        remaining[i] != '\r') {             // Checks for extra characters.
					valid = false;                          // Marks the input as invalid.
				}
			}

			if (valid) {                                   // Checks if there are no extra characters.
				if (price >= 0) {                          // Makes sure the price is not negative.
					if (price <= MAX_PRICE) {              // Makes sure the price is not too high.
						return price;                      // Returns the valid price.
					}
				}
			}
		}

		cout << "Invalid price. Enter a number from 0 to "
		     << MAX_PRICE << ": ";          // Asks again if the price is invalid.
	}
}

// Displays all inventory items.
void displayItems(const vector<string>& names,
                  const vector<int>& qty,
                  const vector<double>& prices) {

	if (names.empty()) {                       // Checks if the inventory is empty.
		cout << "No inventory items." << endl; // Displays a message.
		return;                                // Stops the function.
	}

	cout << "\nItem Name\tQuantity\tPrice ($)" << endl; // Prints the column headings.

	for (int i = 0; i < names.size(); i++) { // Goes through every inventory item.
		cout << names[i] << "\t\t"           // Prints the item name.
		     << qty[i] << "\t\t"             // Prints the item quantity.
		     << prices[i] << endl;           // Prints the item price.
	}
}

// Finds an item and removes it from all three vectors.
void deleteItem(vector<string>& names,
                vector<int>& qty,
                vector<double>& prices) {

	if (names.empty()) {                    // Checks if there are no items.
		cout << "No inventory items." << endl; // Displays a message.
		return;                            // Stops the function.
	}

	string target; // Stores the name of the item to delete.

	cout << "Enter item name to delete: "; // Asks which item to delete.
	if (!getline(cin, target)) {           // Gets the item name.
		return;
	}

	// Find the item using Robert's search function.
	int index = findByName(names, target); // Gets the item's position.

	if (index == -1) {                     // Checks if the item was not found.
		cout << "Item not found." << endl; // Displays an error message.
		return;                            // Stops the function.
	}

	// Move the remaining items forward.
	for (int i = index; i < names.size() - 1; i++) {    // Goes through items after the deleted item.
		names[i] = names[i + 1];                        // Moves the next name forward.
		qty[i] = qty[i + 1];                            // Moves the next quantity forward.
		prices[i] = prices[i + 1];                      // Moves the next price forward.
	}

	// Remove the last entry from each vector.
	names.pop_back();       // Removes the last name.
	qty.pop_back();         // Removes the last quantity.
	prices.pop_back();      // Removes the last price.

	cout << "Item deleted successfully." << endl; // Confirms the deletion.
}

// ----------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------------------------------

// Main menu integration (assembled from the team's Milestone 2 design).
// Connects all team members' functions.
int main() {
    vector<string> itemNames; 
    vector<int> quantities;   
    vector<double> prices;    

    // STEVEN - Sets the inventory file name and loads saved inventory.
    const string filename = "inventory.txt";
    loadFromFile(filename, itemNames, quantities, prices);

    // AMMAR - Runs the menu until the user exits.
    while (true) {                       // Repeats the menu continuously.
        showMenu();                      // Displays the menu options.
        int choice = readValidInt(1, 7); // Gets a valid menu choice from 1 to 7.

        // ERIS - Adds a new inventory item.
        if (choice == 1) {
            addItem(itemNames, quantities, prices);
        }

        // AMMAR - Displays all inventory items.
        else if (choice == 2) {                              // Checks if the user selected display items.
            displayItems(itemNames, quantities, prices);     // Calls the displayItems function.
        }

        // ROBERT - Searches for an item using linear search.
        else if (choice == 3) {
            string target;

            cout << "Enter item name to search: ";

            // AMMAR - Gets and validates the item name.
            do {
                if (!getline(cin, target)) {    // Reads the item name and checks if input ended.
                    break;                      // Stops searching if input ended.
                }

                if (target.find_first_not_of(" \t\r\n\v\f") == string::npos) {  // Checks if the name is empty or only spaces.
                    cout << "Invalid item name!" << endl;                       // Asks the user to enter a valid name.
                }

            } while (target.find_first_not_of(" \t\r\n\v\f") == string::npos);  // Repeats until a valid name is entered.

            if (cin) {                                      // Checks if input is still working.
                int index = findByName(itemNames, target);  // Searches for the item and stores its index.

                
                if (index == -1) {                          // Checks if the item was not found.
                    cout << "Item not found." << endl;      // Tells the user the item does not exist.
                }
                else {
                    cout << "Item found at index " << index
                         << " (position " << index + 1 << ")." << endl; // Displays the item's location in the inventory.
                }
            }
        }

        // ERIS - Handles updating items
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

        // ROBERT - Sorts inventory using bubble sort.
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

        // STEVEN - Displays inventory statistics.
        else if (choice == 6) {
            showStatistics(quantities);
        }

        // STEVEN - Saves inventory before closing.
        else if (choice == 7 || choice == -1) {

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
