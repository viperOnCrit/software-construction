// simulates a shootout's math chances
// name: Joey Katz
// ID: jak0109
// filename: project2_Katz_jak0109.cpp
// Compile: g++ project2_Katz_jak0109.cpp
// execute: ./a.out
// i have recived help from an outside class mate catter, he helped me fix simulation() not accepting Aaron_Shoots1() properly
#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;

bool aaronAlive = true;
bool bobAlive = true;
bool charlieAlive = true;
const int runCount = 10000;
const int aaronAcc = 33;
const int bobAcc = 50;
const int charlieAcc = 100;

// used for make sure the right target is shot
bool shotAaron = false;
bool shotBob = false;
bool shotCharlie = false;

// resets the shotAaron, shotBob,and ShotCharile
void resetShot()
{
    shotAaron = false;
    shotBob = false;
    shotCharlie = false;
}

// returns "alive" or "dead" if the bool is true or false, respectfully
string deadOrAlive(bool status)
{
    if (status)
    {
        return "alive";
    }
    else
    {
        return "dead";
    }
}

// tests the at_lest_two_alive function

// check if at least to are alive
bool at_least_two_alive(bool aAlive, bool bAlive, bool cAlive)
{
    int amountAlive = 0;
    if (aAlive)
    {
        amountAlive++;
    }
    if (bAlive)
    {
        amountAlive++;
    }
    if (cAlive)
    {
        amountAlive++;
    }
    return amountAlive >= 2;
}

// generic shoot, will kill target if accuracy check is pased
void shoot(float acc, bool &target)
{
    if (rand() % 100 <= acc)
    {
        target = false;
    }
}

void Aaron_shoots1(bool &bAlive, bool &cAlive)
{
    if (cAlive)
    {
        shotCharlie = true;
        shoot(aaronAcc, cAlive);
        return;
    }
    if (bAlive)
    {
        shotBob = true;
        shoot(aaronAcc, bAlive);
    }
}

void Bob_shoots(bool &aAlive, bool &cAlive)
{
    if (cAlive)
    {
        shotCharlie = true;
        shoot(bobAcc, cAlive);
        return;
    }
    if (aAlive)
    {
        shotAaron = true;
        shoot(bobAcc, aAlive);
    }
}

void Charlie_shoots(bool &aAlive, bool &bAlive)
{
    if (bAlive)
    {
        shotBob = true;
        shoot(charlieAcc, bAlive);
        return;
    }
    if (aAlive)
    {
        shotAaron = true;
        shoot(charlieAcc, aAlive);
    }
}

void Aaron_shoots2(bool &bAlive, bool &cAlive)
{
    if (cAlive)
    {
        if (bAlive)
        {
            // don't shoot if both live
            return;
        }
        else
        {
            shotCharlie = true;
            shoot(aaronAcc, cAlive);
        }
        return;
    }
    if (bAlive)
    {
        shotBob = true;
        shoot(aaronAcc, bAlive);
    }
}

void unitTest1()
{
    int casenum = 0;
    // loops through all possible options with bool
    for (size_t a = 0; a < 2; a++)
    {
        aaronAlive = !(bool)a;
        for (size_t b = 0; b < 2; b++)
        {
            bobAlive = !(bool)b;
            for (size_t c = 0; c < 2; c++)
            {
                charlieAlive = !(bool)c;
                casenum++;
                std::cout << "\tCase " << casenum
                          << ": Aaron " << deadOrAlive(aaronAlive)
                          << ", Bob " << deadOrAlive(bobAlive)
                          << ", Charlie " << deadOrAlive(charlieAlive) << endl;
                if ((!aaronAlive && !bobAlive && !charlieAlive) || (aaronAlive && !bobAlive && !charlieAlive) || (!aaronAlive && bobAlive && !charlieAlive) || (!aaronAlive && !bobAlive && charlieAlive))
                {
                    assert(!at_least_two_alive(aaronAlive, bobAlive, charlieAlive));
                    cout << "\tCase passed ...\n";
                }
                else
                {
                    assert(at_least_two_alive(aaronAlive, bobAlive, charlieAlive));
                    cout << "\tCase passed ...\n";
                }
            }
        }
    }
}

void unitTest2()
{
    int casenum = 0;
    for (size_t c = 0; c < 2; c++)
    {
        for (size_t b = 0; b < 2; b++)
        {
            casenum++;
            if (casenum == 4)
            {
                return;
            }
            charlieAlive = !(bool)c;
            bobAlive = !(bool)b;
            resetShot();
            std::cout << "\tCase " << casenum
                      << ": Bob " << deadOrAlive(bobAlive)
                      << ", Charlie " << deadOrAlive(charlieAlive) << endl;
            Aaron_shoots1(bobAlive, charlieAlive);
            if (casenum == 3)
            {
                assert(shotBob);
                assert(!shotCharlie);
                cout << "\tAaron is shooting at Bob\n";
            }
            else
            {
                assert(!shotBob);
                assert(shotCharlie);
                cout << "\tAaron is shooting at Charlie\n";
            }
        }
    }
}

// tests Bob_shoots(bool,bool)
void unitTest3()
{
    int casenum = 0;
    for (size_t c = 0; c < 2; c++)
    {
        for (size_t a = 0; a < 2; a++)
        {
            casenum++;
            if (casenum == 4)
            {
                return;
            }
            resetShot();
            aaronAlive = !(bool)a;
            charlieAlive = !(bool)c;
            std::cout << "\tCase " << casenum
                      << ": Aaron " << deadOrAlive(aaronAlive)
                      << ", Charlie " << deadOrAlive(charlieAlive) << endl;
            Bob_shoots(aaronAlive, charlieAlive);
            if (casenum == 3)
            {
                assert(shotAaron);
                assert(!shotCharlie);
                cout << "\tBob is shooting at Aaron\n";
            }
            else
            {
                assert(!shotAaron);
                assert(shotCharlie);
                cout << "\tBob is shooting at Charlie\n";
            }
        }
    }
}

// tests Charlie_shoots(bool,bool)
void unitTest4()
{
    int casenum = 0;
    for (size_t b = 0; b < 2; b++)
    {
        for (size_t a = 0; a < 2; a++)
        {
            casenum++;
            if (casenum == 4)
            {
                return;
            }
            resetShot();
            aaronAlive = !(bool)a;
            bobAlive = !(bool)b;
            std::cout << "\tCase " << casenum
                      << ": Aaron " << deadOrAlive(aaronAlive)
                      << ", Bob " << deadOrAlive(bobAlive) << endl;
            Charlie_shoots(aaronAlive, bobAlive);
            if (casenum == 3)
            {
                assert(shotAaron);
                assert(!shotBob);
                cout << "\tCharlie is shooting at Aaron\n";
            }
            else
            {
                assert(!shotAaron);
                assert(shotBob);
                cout << "\tCharlie is shooting at Bob\n";
            }
        }
    }
}

// tests Aaron_shoots2(bool, bool)
void unitTest5()
{
    int casenum = 0;
    for (size_t c = 0; c < 2; c++)
    {
        for (size_t b = 0; b < 2; b++)
        {
            casenum++;
            if (casenum == 4)
            {
                return;
            }
            resetShot();
            charlieAlive = !(bool)c;
            bobAlive = !(bool)b;
            std::cout << "\tCase " << casenum
                      << ": Bob " << deadOrAlive(bobAlive)
                      << ", Charlie " << deadOrAlive(charlieAlive) << endl;
            Aaron_shoots2(bobAlive, charlieAlive);
            if (casenum == 1)
            {
                assert(!shotBob);
                assert(!shotCharlie);
                cout << "\tAaron intentionally misses his first shot\n";
            }
            else if (casenum == 3)
            {
                assert(shotBob);
                assert(!shotCharlie);
                cout << "\tAaron is shooting at Bob\n";
            }
            else
            {
                assert(!shotBob);
                assert(shotCharlie);
                cout << "\tAaron is shooting at Charlie\n";
            }
        }
    }
}

// runs a simulation over runCout amount, prints out the amount of duels won by each player and returns player1's win percent
float simulation(bool &aAlive, bool &bAlive, bool &cAlive, int runCount, void Aaron_shoots(bool &, bool &))
{
    // setup wins for each player
    float aWins = 0;
    float bWins = 0;
    float cWins = 0;

    for (size_t i = 0; i < runCount; i++)
    {
        // reset living status
        aAlive = true;
        bAlive = true;
        cAlive = true;

        while (at_least_two_alive(aAlive, bAlive, cAlive))
        {
            if (aAlive)
            {
                Aaron_shoots(bAlive, cAlive);
            }
            if (bobAlive)
            {
                Bob_shoots(aAlive, cAlive);
            }
            if (charlieAlive)
            {
                Charlie_shoots(aAlive, bAlive);
            }
        }
        if (aAlive)
        {
            aWins++;
        }
        if (bAlive)
        {
            bWins++;
        }
        if (cAlive)
        {
            cWins++;
        }
    }
    float aWinChance = (aWins / runCount) * 100;
    float bWinChance = (bWins / runCount) * 100;
    float cWinChance = (cWins / runCount) * 100;
    cout << "\nAaron won " << aWins << "/" << runCount << " duels or " << aWinChance << "%"
         << "\nBob won " << bWins << "/" << runCount << " duels or " << bWinChance << "%"
         << "\nAaron won " << cWins << "/" << runCount << " duels or " << cWinChance << "%";
    return aWinChance;
}

int main(int argc, char const *argv[])
{
    cout << "*** Welcome to Joey's Duel Simulator ***\n";
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";
    srand(time(0));

    // unit testing 1
    unitTest1();
    cout << "Press Enter to continue...";
    cin.ignore(); // Pause Command for Linux Terminal

    cout << "\nUnit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    // add unit testing 2 here
    unitTest2();
    cout << "Press Enter to continue...";
    cin.ignore();

    cout << "\nUnit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";
    // add unit testing 3 here
    unitTest3();
    cout << "Press Enter to continue...";
    cin.ignore();

    cout << "\nUnit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";
    // add unit testing 4 here
    unitTest4();
    cout << "Press Enter to continue...";
    cin.ignore();

    cout << "\nUnit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    // add unit testing 5 here
    unitTest5();
    cout << "Press Enter to continue...";
    cin.ignore();

    cout << "Ready to test strategy 1 (run " << runCount << " times):\n"
         << "Press any key to continue... ";
    cin.ignore();
    // begin first test case
    float aaronWinChance1 = simulation(aaronAlive, bobAlive, charlieAlive, runCount, Aaron_shoots1);

    cout << "\n\nReady to test strategy 2 (run " << runCount << " times):\n"
         << "Press any key to continue... ";
    cin.ignore();
    // begin second test case
    float aaronWinChance2 = simulation(aaronAlive, bobAlive, charlieAlive, runCount, Aaron_shoots2);
    if (aaronWinChance1 > aaronWinChance2)
    {
        cout << "\n\nStrategy 1 is better than strategy 2.";
    }
    else
    {
        cout << "\n\nStrategy 2 is better than strategy 1.";
    }
    return 0;
}
