#include <iostream>
#include <string>
#include <fstream>
using namespace std;

int main(int argc, char* argv[])
{
    string medicine[50];
    int quantity[50];
    float price[50];

    int count = 0;
    int choice;

    // Load saved medicines from file
    ifstream inFile("medicines.txt");

    while (inFile >> medicine[count] >> quantity[count] >> price[count])
    {
        count++;
        if (count >= 50)
            break;
    }

    inFile.close();

    // Add original medicines if file is empty
    if (count == 0)
    {
        medicine[0] = "Panadol";
        medicine[1] = "Brufen";
        medicine[2] = "Calpol";
        medicine[3] = "Disprin";
        medicine[4] = "Rigix";
        medicine[5] = "Augmentin";

        int q[] = {50, 40, 30, 25, 20, 15};
        float p[] = {30, 45, 120, 20, 100, 250};

        for (int i = 0; i < 6; i++)
        {
            quantity[i] = q[i];
            price[i] = p[i];
        }

        count = 6;
    }

    // Display medicines
    // Search medicine from website
if (argc > 1 && string(argv[1]) == "search")
{
    string searchName = argv[2];
    bool found = false;

    for (int i = 0; i < count; i++)
    {
        if (medicine[i] == searchName)
        {
            cout << "Medicine: " << medicine[i] << endl;
            cout << "Quantity: " << quantity[i] << endl;
            cout << "Price: " << price[i] << endl;

            found = true;
            break;
        }
    }

    if (found == false)
    {
        cout << "Medicine Not Found!";
    }

    return 0;
}
    if (argc > 1 && string(argv[1]) == "display")
    {
        for (int i = 0; i < count; i++)
        {
            cout << "Medicine: " << medicine[i] << endl;
            cout << "Quantity: " << quantity[i] << endl;
            cout << "Price: " << price[i] << endl;
            cout << "----------------------" << endl;
        }

        return 0;
    }

    // Add medicine from website
    if (argc > 1 && string(argv[1]) == "add")
    {
        if (count < 50)
        {
            medicine[count] = argv[2];
            quantity[count] = stoi(argv[3]);
            price[count] = stof(argv[4]);
            count++;
        }
    }

    // Save all medicines in file
    ofstream outFile("medicines.txt");

    for (int i = 0; i < count; i++)
    {
        outFile << medicine[i] << " "
                << quantity[i] << " "
                << price[i] << endl;
    }

    outFile.close();

    // Original terminal menu
    if (argc == 1)
    {
        do
        {
            cout << "\n===== PHARMACY MANAGEMENT SYSTEM =====";
            cout << "\n1. Display Medicines";
            cout << "\n2. Add Medicine";
            cout << "\n3. Search Medicine";
            cout << "\n4. Exit";

            cout << "\nEnter your choice: ";
            cin >> choice;

            if (choice == 1)
            {
                for (int i = 0; i < count; i++)
                {
                    cout << "\nMedicine: " << medicine[i];
                    cout << "\nQuantity: " << quantity[i];
                    cout << "\nPrice: " << price[i];
                }
            }
            else if (choice == 2)
            {
                if (count < 50)
                {
                    cout << "\nEnter Medicine Name: ";
                    cin >> medicine[count];

                    cout << "Enter Quantity: ";
                    cin >> quantity[count];

                    cout << "Enter Price: ";
                    cin >> price[count];

                    count++;

                    ofstream saveFile("medicines.txt");

                    for (int i = 0; i < count; i++)
                    {
                        saveFile << medicine[i] << " "
                                 << quantity[i] << " "
                                 << price[i] << endl;
                    }

                    saveFile.close();

                    cout << "\nMedicine Added Successfully!";
                }
                else
                {
                    cout << "\nMedicine Storage is Full!";
                }
            }
            else if (choice == 3)
            {
                string searchName;
                bool found = false;

                cout << "\nEnter Medicine Name: ";
                cin >> searchName;

                for (int i = 0; i < count; i++)
                {
                    if (medicine[i] == searchName)
                    {
                        cout << "\nMedicine Found!";
                        cout << "\nName: " << medicine[i];
                        cout << "\nQuantity: " << quantity[i];
                        cout << "\nPrice: " << price[i];

                        found = true;
                        break;
                    }
                }

                if (!found)
                    cout << "\nMedicine Not Found!";
            }
            else if (choice == 4)
            {
                cout << "\nThank You for Using Pharmacy System!";
            }
            else
            {
                cout << "\nInvalid Choice!";
            }

        } while (choice != 4);
    }

    return 0;
}

