// calculates interest and how long it will take to pay off the loan
// name: Joey Katz
// ID: jak0109
// filename: project1_Katz_jak0109.cpp
// Compile: g++ project1_Katz_jak0109.cpp
// execute: ./a.out
// i have recived help from an outside class mate catter, which explained why inputing a letter would glitch out really hard
// i have moddified the hint code, taking the formating as a base for my output
// patrick gordon has helped me figure out how to setup the exit on text entry feature.

#include <iostream>
using namespace std;

// check if string is only numbers
int isNumber(string str)
{
    for (int i = 0; i < str.size(); i++)
    {
        if ((isdigit(str[i]) && str[i] != '.'))
        {
            return false;
        }
    }
    return true;
}

// globals declared
double balance;
double interestRate;
double monthlyPayment;
double totalInterest;

int main()
{
    // code from the hint section to clamp the decimals
    cout.setf(ios::fixed);
    cout.setf(ios::showpoint);
    cout.precision(2);

    // get ballance
    cout << "Loan Amount: ";
    cin >> balance;
    while (balance <= 0)
    {
        
        string input;
        cout << "balance is bellow zero, please input a num above 0 or input a letter to exit: ";
        cin >> input;

        if (isNumber(input))
        {
            exit(0);
        }
        balance = stod(input);
    }

    // get interest rate per year
    cout << "Interest Rate (% per year): ";
    cin >> interestRate;
    while (interestRate <= 0)
    {
        string input;
        cout << "Interest Rate is bellow zero, please input a num above 0 or input a letter to exit: ";
        cin >> input;

        if (isNumber(input))
        {
            exit(0);
        }
        interestRate = stod(input);
    }

    // convert year to month
    interestRate = interestRate / 12;
    // get monthly payment
    cout << "Monthly Payments: ";
    cin >> monthlyPayment;
    while (monthlyPayment <= interestRate * balance * .01)
    {
        string input;
        cout << "monthly payment must be higher than $"
             << interestRate * balance * .01
             << ", please input a higher value or input a letter to exit: ";
        cin >> input;

        if (isNumber(input))
        {
            exit(0);
        }
        balance = stod(input);
    }

    cout << endl;
    // print out header
    // AMORTIZATION TABLE
    cout << "*****************************************************************\n"
         << "\tAmortization Table\n"
         << "*****************************************************************\n"
         << "Month\tBalance\t\tPayment\tRate\tInterest\tPrincipal\n";

    // begin calculating
    int month = 0;

    while (balance > 0)
    {
        if (month == 0)
        {
            cout << month << "\t$" << balance;
            if (balance < 1000)
                cout << "\t"; // Formatting MAGIC
            cout << "\t"
                 << "N/A\tN/A\tN/A\t\tN/A\n";
        }
        else
        {
            // calculated interest and principal
            double interest = balance * interestRate * .01;
            totalInterest += interest;
            double principal = monthlyPayment - interest;
            balance -= principal;
            if (balance < 0)
            {
                balance = 0;
            }

            // display information
            cout << month << "\t$"
                 << balance << "\t\t$"
                 << monthlyPayment << "\t"
                 << interestRate << "\t$"
                 << interest << "\t\t$"
                 << principal << "\n";
        }
        month++;
    }
    cout << "***************************************************************\n\n"
         << "It takes " << month << " months to pay off the loan\n"
         << "Total interest paid is: $" << totalInterest << std::endl;
    return 0;
}
