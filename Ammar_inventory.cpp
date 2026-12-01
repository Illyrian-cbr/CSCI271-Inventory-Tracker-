#include <iostream>
#include <string>
#include <vector>

using namespace std;

void showMenu()
{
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

int readValidInt(int min, int max)
{
    int number;
    cin >> number;

    while (cin.fail() || number < min || number > max)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cout << "Enter a number from " << min
             << " to " << max << ": ";
        cin >> number;
    }

    return number;
}

double readValidPrice()
{
    double price;
    cin >> price;

    while (cin.fail() || price < 0)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cout << "Price cannot be negative. Enter price: ";
        cin >> price;
    }

    return price;
}

void displayItems(const vector<string>& names,
                  const vector<int>& qty,
                  const vector<double>& prices)
{
    if (names.empty())
    {
        cout << "No inventory items." << endl;
        return;
    }

    cout << "\nItem Name\tQuantity\tPrice" << endl;

    for (int i = 0; i < names.size(); i++)
    {
        cout << names[i] << "\t\t"
             << qty[i] << "\t\t$"
             << prices[i] << endl;
    }
}

void deleteItem(vector<string>& names,
                vector<int>& qty,
                vector<double>& prices)
{
    if (names.empty())
    {
        cout << "No inventory items." << endl;
        return;
    }

    string target;
    int index = -1;

    cin.ignore(1000, '\n');
    cout << "Enter item name to delete: ";
    getline(cin, target);

    for (int i = 0; i < names.size(); i++)
    {
        if (names[i] == target)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "Item not found." << endl;
        return;
    }

    for (int i = index; i < names.size() - 1; i++)
    {
        names[i] = names[i + 1];
        qty[i] = qty[i + 1];
        prices[i] = prices[i + 1];
    }

    names.pop_back();
    qty.pop_back();
    prices.pop_back();

    cout << "Item deleted successfully." << endl;
}
