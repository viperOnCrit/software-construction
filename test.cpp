#include <iostream>
using namespace std;
int main()
{
    double a = 30;
    double b = 100000.0;
    double pi = 3.1415926;
    double pi_round = 3.14151926;
    cout.precision(5);
    cout << showpoint << a << "\t" << b << "\t" << pi <<      "\t" << pi_round << endl;
    cout << noshowpoint << a << "\t" << b << "\t" << pi << "\t" << pi_round << endl;
    cout << fixed << a << "\t" << b << "\t" << pi << "\t" << pi_round << endl;
}