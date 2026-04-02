// using linked lists to create trivia questions, user can add their own as well.
// name: Joey Katz
// ID: jak0109
// filename: project4_Katz_jak0109.cpp
// Compile: g++ project4_Katz_jak0109.cpp
// execute: ./a.out
// patrick helped me make the TriviaNode sctruct and Trivia class
#include <string>
#include <iostream>
#include <assert.h>
using namespace std;
#define UNIT_TESTING

int points = 0;
int questionCount;

struct TriviaNode
{
    string question;
    string answer;
    int value;
    TriviaNode *next;

public:
    bool isNext()
    {
        return next != NULL;
    }
};

class Trivia // add an iterator to this function
{
    TriviaNode *head;
    TriviaNode *tail;

public:
    Trivia() { head = NULL; }

    void insertTrivia(string q, string a, int v)
    {
        TriviaNode *tmp = new TriviaNode;
        tmp->question = q;
        tmp->answer = a;
        tmp->value = v;
        if (head == NULL)
        {
            head = tmp;
            tail = tmp;
        }
        else
        {
            tail->next = tmp;
            tail = tail->next;
        }
    }

    TriviaNode *getNode(int num)
    {
        // edge case, this will never happen in normal useage, but it prob for the best to add it just in case
        if (num < 0)
        {
            return NULL;
        }
        TriviaNode *itr = head;
        if (head == NULL)
        {
            return NULL;
        }
        for (size_t i = 0; i < num; i++)
        {
            if (itr->next == NULL)
            {
                return NULL;
            }
            itr = itr->next;
        }
        return itr;
    }
};

// hard codes the first 3 questions
void initQuestionList(Trivia &qList)
{

    qList.insertTrivia("How long was the shortest war on record? (Hint: how many minutes)", "38", 100);
    qList.insertTrivia("What was Bank of America's original name? (Hint: Bank of Italy or Bank of German)?", "Bank of Italy", 50);
    qList.insertTrivia("What is the best-selling video game of all time? (Hint: Call of Duty or Wii Sports)?", "Wii Sports", 20);
}

//adds a question to the linked list
void addQuestion(Trivia &qList)
{
    string question;
    string answer;
    int value;
    // used to convert string to int
    string tempValue;
    // input question
    cout << "input question: ";
    getline(cin, question);
    // input answer
    cout << "input answer: ";
    getline(cin, answer);
    // input value
    cout << "input point value: ";
    getline(cin, tempValue);
    value = stoi(tempValue);
    // add to the end of the list
    qList.insertTrivia(question, answer, value);
}

//asks a question from the linked list
int askQuestion(Trivia qList, int numAsk)
{
    if (numAsk < 1)
    {
        cout << "WARNING - number of trivia to be asked must equal to or be larger than 1." << endl;
        return -1;
    }
    TriviaNode *question = qList.getNode(numAsk - 1);
    if (question == NULL)
    {
        cout << "WARNING - There is only " << questionCount << " trivia in the list." << endl;
        return -1;
    }
    string userAns;
    // ask question here
    cout << "Question: " << question->question
         << "\nAnswer: ";
    getline(cin, userAns);

    // check is answer is correct
    if (userAns.compare(question->answer) == 0)
    {
        cout << "Your answer is correct. You receive " << question->value << " points." << endl;
        points += question->value;
        return 0;
    }
    cout << "Your answer is wrong. The correct answer is: " << question->answer << "." << endl;
    return 1;
    // give points if correct and return 1

    // don't give points if incorect and return 0
}

//iterates through all questions and askes every single question
void askAllQuestions(Trivia qList, int questionCount)
{
    for (size_t i = 1; i < questionCount + 1; i++)
    {
        askQuestion(qList, i);
        cout << "Your total Points: " << points << endl
             << endl;
    }
}

//testing functions
void unitTest()
{
    // setup list
    Trivia questions = Trivia();
    initQuestionList(questions);
    questionCount = 3;
    cout << "***This is a debugging version ***";

    // test case 1, ask nothing / no question
    cout << "Unit Test Case 1: Ask no question. The program should give a warning message." << endl;
    assert(askQuestion(questions, 0) == -1);
    cout << "Case 1 Passed" << endl
         << endl;

    // test case 2.1 ask 1 question, answer incorrect
    cout << "Unit Test Case 2.1: Ask 1 question in the linked list. The tester enters an incorrect answer." << endl;
    assert(askQuestion(questions, 1) == 1);
    cout << "Case 2.1 passed" << endl
         << endl;

    // test case 2.2 ask 1 question, answer correct
    cout << "Unit Test Case 2.2: Ask 1 question in the linked list. The tester enters a correct answer." << endl;
    assert(askQuestion(questions, 1) == 0);
    cout << "Case 2.1 passed" << endl
         << endl;

    // test case 3 display all questions
    cout << "Unit Test Case 3: Ask all the questions of the last trivia in the linked list." << endl;
    askAllQuestions(questions, questionCount);
    cout << "case 3 Passed" << endl
         << endl;

    // test case 4, ask a question outside the list
    cout << "Unit Test Case 4: Ask 5 questions in the linked list." << endl;
    assert(askQuestion(questions, 5) == -1);
    cout << "Case 4 Passed" << endl
         << endl;

    cout << "*** End of the Debugging Version ***";
}

int main()
{
#ifdef UNIT_TESTING
    unitTest();
#else

    // standard mode
    // declare vairables

    Trivia questions = Trivia();
    initQuestionList(questions);
    questionCount = 3;
    // print welcome info
    cout << "*** Welcome to Joey's trivia quiz game ***\n";
    string userInput;
    // do while user input is Y
    do
    {
        // add question
        addQuestion(questions);
        questionCount++;
        cout << "continue? (Y/N): ";
        getline(cin, userInput);
        // ask if want to continue (Y/N) (clairify input)
    } while (userInput == "Y");

    // ask all questions
    askAllQuestions(questions, questionCount);
    
    // finish up
    cout << "*** Thank you for playing the trivia quiz game. Goodbye! ***";
#endif
    return 0;
}
