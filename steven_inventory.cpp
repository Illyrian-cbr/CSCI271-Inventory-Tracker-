#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

int readValidInt(int min, int max);

void showStatistics(const vector<int>& qty) {


    if (qty.empty()) {
        cout << "Inventory is empty!" << endl;
        return;
    }
    
    int total = 0;
    int highest = qty[0];
    int lowest = qty[0];

    for (int i = 0; i < qty.size(); i++) {

        total += qty[i];

        if (qty[i] > highest) {
            highest = qty[i];
        }

        if (qty[i] < lowest) {
            lowest = qty[i];
        }
    }

    // Calculate the average quantity
    double average = static_cast<double>(total) / qty.size();

    // Ask the user to enter a quantity threshold
    cout << "Enter quantity threshold: ";
    int threshold = readValidInt(0, 00);

    int count = 0;

    // Loop through the quantity vector and check each item
    for (int i = 0; i < qty.size(); i++) {

        // If the quantity is below the threshold,
        // increase the count by one
        if (qty[i] < threshold) {
            count++;
        }
    }

    // Display all inventory statistics
    cout << "\nInventory Statistics" << endl;
    cout << "Total Quantity: " << total << endl;
    cout << "Average Quantity: " << average << endl;
    cout << "Highest Quantity: " << highest << endl;
    cout << "Lowest Quantity: " << lowest << endl;
    cout << "Items Below Threshold: " << count << endl;
}


bool loadFromFile(const string& file,
                  vector<string>& names,
                  vector<int>& qty,
                  vector<double>& prices) {

    // Open the file to read saved inventory
    ifstream inFile(file);

    // Check if the file can be opened
    if (!inFile.is_open()) {
        cout << "No saved inventory found." << endl;
        return false;
    }

    // Clear the vectors to avoid duplicate items
    names.clear();
    qty.clear();
    prices.clear();

    string itemName;
    int itemQuantity;
    double itemPrice;

    // Read each item from the file
   while (getline(inFile, itemName)) {

    // Read the quantity and price
    if (!(inFile >> itemQuantity >> itemPrice)) {
        break;
    }

    // Remove the leftover newline
    inFile.ignore(10000, '\n');

    // Make sure the saved values are valid
    if (itemName.empty() || itemQuantity < 0 ||
        itemPrice < 0) {
        continue;
    }

    // Add the saved information to the vectors
    names.push_back(itemName);
    qty.push_back(itemQuantity);
    prices.push_back(itemPrice);
}

    // Close the file after loading
    inFile.close();

    cout << "Inventory loaded successfully!" << endl;

    return true;
}


bool saveToFile(const string& file,
                const vector<string>& names,
                const vector<int>& qty,
                const vector<double>& prices) {

    // Open the file to save inventory
    ofstream outFile(file);

    // Check if the file opened successfully
    if (!outFile.is_open()) {
        cout << "Unable to open file!" << endl;
        return false;
    }

    // Loop through the vectors and save each item
    for (int i = 0; i < names.size(); i++) {

        outFile << names[i] << endl;
        outFile << qty[i] << " " << prices[i] << endl;
    }

    // Close the file after saving
    outFile.close();

    // Check if an error occurred while saving
    if (outFile.fail()) {
        cout << "Unable to save inventory!" << endl;
        return false;
    }

    cout << "Inventory saved successfully!" << endl;

    return true;
}