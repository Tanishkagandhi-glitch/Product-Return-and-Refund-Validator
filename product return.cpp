
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Product
{
public:
    string name, category;
    int price, allowed;

    void input()
    {
        cout << "Enter Product Name: ";
        cin >> name;

        cout << "Enter Category: ";
        cin >> category;

        cout << "Enter Price: ";
        cin >> price;

        cout << "Return Allowed? (1=Yes, 0=No): ";
        cin >> allowed;
    }
};

class Order
{
public:
    int orderId;
    const int returnDays;

    Order(int id, int days) : returnDays(days)
    {
        orderId = id;
    }
};

class ReturnRequest
{
public:
    int days, used;

    void input()
    {
        cout << "Enter Days Since Purchase: ";
        cin >> days;

        cout << "Product Used? (1=Yes, 0=No): ";
        cin >> used;
    }
};

class ReturnException
{
public:
    string message;

    ReturnException(string msg)
    {
        message = msg;
    }
};

class WindowExpired : public ReturnException
{
public:
    WindowExpired() : ReturnException("Return time expired")
    {
    }
};

class NonReturnable : public ReturnException
{
public:
    NonReturnable() : ReturnException("Product is not returnable")
    {
    }
};

class ProductUsed : public ReturnException
{
public:
    ProductUsed() : ReturnException("Product is already used")
    {
    }
};

class ReturnDesk
{
public:
    void checkReturn(Product p, Order o, ReturnRequest r)
    {
        ofstream file("returns_log.txt", ios::app);

        try
        {
            if (p.allowed == 0)
                throw NonReturnable();

            if (r.days > o.returnDays)
                throw WindowExpired();

            if (r.used == 1)
                throw ProductUsed();

            cout << "\nReturn Approved!";
            cout << "\nRefund Amount: Rs. " << p.price << endl;

            file << "APPROVED - Order ID: " << o.orderId
                 << " - Refund: " << p.price << endl;
        }
        catch (ReturnException e)
        {
            cout << "\nReturn Rejected: " << e.message << endl;

            file << "REJECTED - Order ID: " << o.orderId
                 << " - " << e.message << endl;
        }

        file.close();
    }

    void showRecords()
    {
        ifstream file("returns_log.txt");
        string line;

        if (!file)
        {
            cout << "\nNo records found.";
            return;
        }

        cout << "\n----- RETURN RECORDS -----\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }
};

int main()
{
    Product p[50];
    Order* o[50];
    ReturnRequest r;

    int n;

    cout << "Enter Number of Orders: ";
    cin >> n;

    if (n <= 0 || n > 50)
    {
        cout << "Invalid Number!";
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter Order Details " << i + 1 << endl;

        p[i].input();

        int id, days;

        cout << "Enter Order ID: ";
        cin >> id;

        cout << "Enter Return Window: ";
        cin >> days;

        o[i] = new Order(id, days);
    }

    ReturnDesk desk;
    int choice = 0;

    while (choice != 3)
    {
        cout << "\n===== RETURN SYSTEM =====";
        cout << "\n1. Check Return";
        cout << "\n2. View Records";
        cout << "\n3. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int id, index = -1;

            cout << "\nEnter Order ID: ";
            cin >> id;

            for (int i = 0; i < n; i++)
            {
                if (o[i]->orderId == id)
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)
            {
                cout << "\nOrder Not Found!";
            }
            else
            {
                r.input();
                desk.checkReturn(p[index], *o[index], r);
            }
        }
        else if (choice == 2)
        {
            desk.showRecords();
        }
        else if (choice == 3)
        {
            cout << "\nThank You!";
        }
        else
        {
            cout << "\nInvalid Choice!";
        }
    }

    for (int i = 0; i < n; i++)
    {
        delete o[i];
    }

    return 0;
}
