#include <iostream> 
#include <vector> 
#include <string> 
#include <limits>
#include <cctype>
using namespace std;

void addItem(vector<string>&names, vector<int>& qty, vector<double>& prices){

    string itemName; 
    bool validName = false;
    do {
    validName = false;
    cout << "Enter item name: ";
    getline(cin, itemName);

    for(int i = 0; i < itemName.length(); i++){
        if(!isspace(itemName[i])){
            validName = true;
        }
    }

    if(validName == false){
        cout << "Invalid item name!" << endl;
    }
    } while(validName == false || itemName.empty());

    int itemQuantity;
    bool invalidInput = false;
    do {
    invalidInput = false;
    cout << "Enter item quantity: ";
    cin >> itemQuantity;
    if(cin.fail()){
        cout << "Invalid input!" << endl;
        invalidInput = true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    else if(itemQuantity < 0) {
        cout << "invalid item quantity!" << endl;
    }
    } while(invalidInput == true || itemQuantity < 0);

    
    double itemPrice;
    bool invalidPriceInput = false;
    do{
    invalidPriceInput = false;
    cout << "Enter item price: ";
    cin >> itemPrice;

    if (cin.fail()){
        cout << "Invalid input!" << endl;
        invalidPriceInput = true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    else if(itemPrice < 0.00){
        cout << "Invalid item price!" << endl;
    }
    }while(invalidPriceInput == true || itemPrice < 0.00);
    cin.ignore();
    
    names.push_back(itemName);
    qty.push_back(itemQuantity);
    prices.push_back(itemPrice);

}

void updateItem(vector<string>&names, vector<int>& qty, vector<double>& prices){
string searchName;
bool validSearchName = false;

do {
    validSearchName = false;

    cout << "Which item would you like to update?: ";
    getline(cin, searchName);

    for (int i = 0; i < searchName.length(); i++) {
        if (!isspace(searchName[i])) {
            validSearchName = true;
        }
    }

    if (validSearchName == false) {
        cout << "Invalid item name!" << endl;
    }

} while (validSearchName == false);

int itemIndex = 0; //this is a temporary value until Robert's search function is connected
if (itemIndex == -1){
    cout << "Item not found!";
    return;
}

int updateChoice;
bool invalidChoice = false;
do{
invalidChoice = false;
cout << "1. Update Quantity" << endl << "2. Update price" << endl;
cin >> updateChoice;

if(cin.fail()){
    cout << "Invalid input! " << endl;
    invalidChoice = true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
else if(updateChoice != 1 && updateChoice != 2){
    cout << "Invalid choice! Please choose between 1 or 2" << endl;
}
}while(invalidChoice == true || updateChoice != 1 && updateChoice != 2);

if(updateChoice == 1){
    int newQuantity;
    bool newQtyFailed = false;
    do{
    newQtyFailed = false;
    cout << "What is the updated quantity?: ";
    cin >>newQuantity;
    
    if(cin.fail()){
        cout << "Invalid input! Enter a valid whole number." << endl;
        newQtyFailed = true;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    else if(newQuantity < 0){
        cout << "Invalid amount!" << endl;
    }

    }while(newQtyFailed == true || newQuantity < 0);
     qty[itemIndex] = newQuantity;
    }
   
else if(updateChoice == 2){
    double newPrice;
    bool invalidnewPrice = false;
    do{
    invalidnewPrice = false;
     cout << "What is the updated price?: ";
    cin >> newPrice;

    if(cin.fail()){
    cout << "Invalid input!" << endl;
    invalidnewPrice = true;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    else if(newPrice < 0.00){
        cout << "Invalid price! Add a price amount of 0 or greater" <<endl;
    }
} while(invalidnewPrice == true || newPrice < 0.00);
prices[itemIndex] = newPrice;
}}

int main() {
vector<string> itemNames;
vector<int> quantities;
vector<double> prices; 

addItem(itemNames, quantities, prices);
updateItem(itemNames, quantities, prices);


return 0;
}