#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Safe integer input to avoid infinite loop on non-number input
int getNumber()
{
    int n;
    while (!(cin >> n))
    {
        if (cin.eof())
        {
            return -1;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a number: ";
    }
    return n;
}

// Membership Plan Class
class Plan
{
public:
    string planName;
    int months;
    int price;

    Plan(string n, int m, int p)
    {
        planName = n;
        months = m;
        price = p;
    }
};

// Member Class
class Member
{
public:
    int id;
    string name;
    int age;
    string plan;
    int validity;
    int paid;

    Member(int i, string n, int a, string p, int v, int amount)
    {
        id = i;
        name = n;
        age = a;
        plan = p;
        validity = v;
        paid = amount;
    }

    void display()
    {
        cout << "\nMember ID: " << id;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nPlan: " << plan;
        cout << "\nValidity: " << validity << " Months";
        cout << "\nPayment: Rs. " << paid << endl;
    }
};

// Gym Management Class
class Gym
{
    vector<Member> members;

    vector<Plan> plans = {
        Plan("Monthly", 1, 1000),
        Plan("Quarterly", 3, 2500),
        Plan("Yearly", 12, 8000)
    };

    int nextId = 1;
    int totalCollection = 0;

public:

    // Display Plans
    void showPlans()
    {
        cout << "\n----- MEMBERSHIP PLANS -----\n";

        int totalPlans = plans.size();
        for (int i = 0; i < totalPlans; i++)
        {
            cout << i + 1 << ". " << plans[i].planName;
            cout << " - " << plans[i].months << " Months";
            cout << " - Rs. " << plans[i].price << endl;
        }
    }

    // Register Member
    void addMember()
    {
        string name;
        int age, choice;

        cin.ignore(1000, '\n');

        cout << "\nEnter Member Name: ";
        if (!getline(cin, name))
        {
            return;
        }

        bool hasChar = false;
        int nameLen = name.length();
        for (int i = 0; i < nameLen; i++)
        {
            if (name[i] != ' ' && name[i] != '\t')
            {
                hasChar = true;
                break;
            }
        }

        if (!hasChar)
        {
            cout << "Name cannot be empty!\n";
            return;
        }

        cout << "Enter Age: ";
        age = getNumber();
        if (age < 12 || age > 100)
        {
            cout << "Invalid Age! Please enter age between 12 and 100.\n";
            return;
        }

        showPlans();

        cout << "Select Plan: ";
        choice = getNumber();

        int totalPlans = plans.size();
        if (choice < 1 || choice > totalPlans)
        {
            cout << "Invalid Plan!\n";
            return;
        }

        Plan p = plans[choice - 1];

        Member m(nextId, name, age, p.planName,
                 p.months, p.price);

        members.push_back(m);

        totalCollection += p.price;

        cout << "\nMember Registered Successfully!";
        cout << "\nMember ID: " << nextId << endl;

        nextId++;
    }

    // Display Members
    void showMembers()
    {
        if (members.empty())
        {
            cout << "\nNo Members Found!\n";
            return;
        }

        int totalMembers = members.size();
        for (int i = 0; i < totalMembers; i++)
        {
            members[i].display();
        }
    }

    // Renew Membership
    void renewMembership()
    {
        int id, choice;

        cout << "\nEnter Member ID: ";
        id = getNumber();

        int totalMembers = members.size();
        int totalPlans = plans.size();

        for (int i = 0; i < totalMembers; i++)
        {
            if (members[i].id == id)
            {
                showPlans();

                cout << "Select New Plan: ";
                choice = getNumber();

                if (choice < 1 || choice > totalPlans)
                {
                    cout << "Invalid Plan!\n";
                    return;
                }

                Plan p = plans[choice - 1];

                members[i].validity += p.months;
                members[i].plan = p.planName;
                members[i].paid += p.price;

                totalCollection += p.price;

                cout << "\nMembership Renewed Successfully!";
                cout << "\nReceipt Amount: Rs. " << p.price << endl;

                return;
            }
        }

        cout << "\nMember Not Found!\n";
    }

    // Manage Payment
    void managePayment()
    {
        int id, amount;

        cout << "\nEnter Member ID: ";
        id = getNumber();

        int totalMembers = members.size();
        for (int i = 0; i < totalMembers; i++)
        {
            if (members[i].id == id)
            {
                cout << "Enter Payment Amount: ";
                amount = getNumber();

                if (amount <= 0)
                {
                    cout << "Invalid Amount!\n";
                    return;
                }

                members[i].paid += amount;
                totalCollection += amount;

                cout << "\nPayment Successful!";
                cout << "\nReceipt Generated!";
                cout << "\nMember Name: " << members[i].name;
                cout << "\nPaid Amount: Rs. " << amount << endl;

                return;
            }
        }

        cout << "\nMember Not Found!\n";
    }

    // Generate Report
    void generateReport()
    {
        int active = 0;
        int totalMembers = members.size();

        for (int i = 0; i < totalMembers; i++)
        {
            if (members[i].validity > 0)
            {
                active++;
            }
        }

        cout << "\n======= GYM REPORT =======";

        cout << "\nTotal Members: " << totalMembers;

        cout << "\nActive Members: " << active;

        cout << "\nExpired Members: "
             << totalMembers - active;

        cout << "\nTotal Collection: Rs. "
             << totalCollection << endl;
    }
};

// Main Function
int main()
{
    Gym g;
    int choice;

    do
    {
        cout << "\n\n===== GYM MANAGEMENT SYSTEM =====";

        cout << "\n1. Register Member";
        cout << "\n2. View Members";
        cout << "\n3. View Membership Plans";
        cout << "\n4. Renew Membership";
        cout << "\n5. Manage Payment";
        cout << "\n6. Generate Report";
        cout << "\n7. Exit";

        cout << "\n\nEnter Your Choice: ";
        choice = getNumber();
        if (cin.eof())
        {
            break;
        }

        switch (choice)
        {
            case 1:
                g.addMember();
                break;

            case 2:
                g.showMembers();
                break;

            case 3:
                g.showPlans();
                break;

            case 4:
                g.renewMembership();
                break;

            case 5:
                g.managePayment();
                break;

            case 6:
                g.generateReport();
                break;

            case 7:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 7);

    return 0;
}
