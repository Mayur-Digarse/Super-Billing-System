#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>

using namespace std;

class Bill
{
private:
    string Item;
    int Rate;
    int Quantity;

public:
    Bill() : Item(""), Rate(0), Quantity(0) {}

    void setItem(string item) { Item = item; }
    void setRate(int rate) { Rate = rate; }
    void setQuant(int quant) { Quantity = quant; }

    string getItem() { return Item; }
    int getRate() { return Rate; }
    int getQuant() { return Quantity; }
};

// ------------------ Add Item ------------------

void addItem()
{
    bool close = false;

    while (!close)
    {
        int choice;
        cout << "\n1. Add Item";
        cout << "\n2. Back to Main Menu";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            Bill b;
            string item;
            int rate, quant;

            cout << "\nEnter Item Name: ";
            cin >> item;

            cout << "Enter Rate: ";
            cin >> rate;

            cout << "Enter Quantity: ";
            cin >> quant;

            b.setItem(item);
            b.setRate(rate);
            b.setQuant(quant);

            ofstream out("Bill.txt", ios::app);

            if (!out)
            {
                cout << "Error: File cannot open!\n";
            }
            else
            {
                out << b.getItem() << " "
                    << b.getRate() << " "
                    << b.getQuant() << endl;

                cout << "Item Added Successfully!\n";
            }

            out.close();
        }
        else if (choice == 2)
        {
            close = true;
        }
        else
        {
            cout << "Invalid Choice!\n";
        }
    }
}

// ------------------ Print Bill ------------------

void printBill()
{
    int total = 0;
    bool close = false;

    while (!close)
    {
        int choice;
        cout << "\n1. Add Item to Bill";
        cout << "\n2. Finish & Print Total";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string item;
            int quant;

            cout << "\nEnter Item Name: ";
            cin >> item;

            cout << "Enter Quantity: ";
            cin >> quant;

            ifstream in("Bill.txt");
            ofstream temp("BillTemp.txt");

            if (!in || !temp)
            {
                cout << "File Error!\n";
                return;
            }

            string itemName;
            int itemRate, itemQuant;
            bool found = false;

            while (in >> itemName >> itemRate >> itemQuant)
            {
                if (item == itemName)
                {
                    found = true;

                    if (quant <= itemQuant)
                    {
                        int amount = itemRate * quant;
                        total += amount;

                        cout << "\nItem | Rate | Quantity | Amount";
                        cout << "\n"
                             << itemName << " | "
                             << itemRate << " | "
                             << quant << " | "
                             << amount << endl;

                        itemQuant -= quant;
                    }
                    else
                    {
                        cout << "Sorry, Not enough stock!\n";
                    }
                }

                temp << itemName << " "
                     << itemRate << " "
                     << itemQuant << endl;
            }

            if (!found)
            {
                cout << "Item Not Found!\n";
            }

            in.close();
            temp.close();

            remove("Bill.txt");
            rename("BillTemp.txt", "Bill.txt");
        }
        else if (choice == 2)
        {
            close = true;
        }
        else
        {
            cout << "Invalid Choice!\n";
        }
    }

    cout << "\nTotal Bill: " << total << endl;
    cout << "Thanks For Shopping!\n";
}

// ------------------ Main Function ------------------

int main()
{
    bool exitProgram = false;

    while (!exitProgram)
    {
        int val;

        cout << "\n===== Super Billing System =====\n";
        cout << "1. Add Item\n";
        cout << "2. Print Bill\n";
        cout << "3. Exit\n";
        cout << "Enter Choice: ";
        cin >> val;

        switch (val)
        {
        case 1:
            addItem();
            break;

        case 2:
            printBill();
            break;

        case 3:
            exitProgram = true;
            cout << "Good Luck!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }
    }

    return 0;
}
