// reads and writes files with interetgers in them.
// name: Joey Katz
// ID: jak0109
// filename: project3_Katz_jak0109.cpp
// Compile: g++ project3_Katz_jak0109.cpp
// execute: ./a.out
// patrick gave me the tip of using selection sort
#include <iostream>
#include <fstream>
const int MAX_SIZE = 100;
using namespace std;

// prints out an array line by line
void printArray(int inputArray[], int arraySize, string fileName)
{
    cout << "The list of " << arraySize << " numbers in file " << fileName << " is:" << endl;
    for (int i = 0; i < arraySize; i++)
    {
        cout << inputArray[i] << endl;
    }
}

// reads the file, returns the size of the array.
int readFile(int inputArray[], string fileName)
{
    ifstream inStream;
    inStream.open((char *)fileName.c_str());
    if (inStream.fail())
    {
        cout << "Input file opening failed." << endl;
        exit(1);
    }
    int index = 0;
    inStream >> inputArray[index];
    while (!inStream.eof())
    {
        index++;
        inStream >> inputArray[index];
    }
    inStream.close();
    return index;
}
//adds two arrays together then sorts them using selection sort
int sort(int array1[], int array1Size, int array2[], int array2Size, int outputArray[])
{
    int outputSize = array1Size + array2Size;
    for (int i = 0; i < array1Size; i++)
    {
        outputArray[i] = array1[i];
    }
    for (size_t i = 0; i < array2Size; i++)
    {
        outputArray[i + array1Size] = array2[i];
    }
    cout << endl;

    int bigestNumIndex;

    for (size_t i = 0; i < outputSize; i++)
    {
        bigestNumIndex = i;
        for (size_t j = i + 1; j < outputSize; j++)
        {
            if (outputArray[j] < outputArray[bigestNumIndex])
            {
                bigestNumIndex = j;
            }
        }
        swap(outputArray[i], outputArray[bigestNumIndex]);
    }

    // dupelicate function above for array2
    return outputSize;
}

//writes to fileName, using inputArray as it's data to be added
//each entry is speperated by an end line in the output
void WriteFile(string fileName, int inputArray[], int arraySize)
{
    ofstream inStream;
    inStream.open((char *)fileName.c_str());
    for (size_t i = 0; i < arraySize; i++)
    {
        inStream << inputArray[i] << endl;
    }
    inStream.close();
}

int main(int argc, char const *argv[])
{
    string fileName1;
    string fileName2;
    string fileName3;

    // first file
    cout << "*** Welcome to Joey's sorting program ***\n"
         << "Enter the first input file name:";
    cin >> fileName1;
    int array1[MAX_SIZE];
    int array1Size = readFile(array1, fileName1);
    printArray(array1, array1Size, fileName1);

    // second file
    cout << "\nEnter the second input file name:";
    cin >> fileName2;
    int array2[MAX_SIZE];
    int array2Size = readFile(array2, fileName2);
    printArray(array2, array2Size, fileName2);


    //sort then display
    int SortedArray[MAX_SIZE];
    int SortedSize = sort(array1, array1Size, array2, array2Size, SortedArray);
    
    cout<< "The sorted list of "<< SortedSize <<" numbers is:";
    for (size_t i = 0; i < SortedSize; i++)
    {
        cout<<" " << SortedArray[i];
    }
    
    //write to file
    cout << "\nEnter the output file name:";
    cin >> fileName3;
    WriteFile(fileName3, SortedArray, SortedSize);
    cout << "*** Please check the new file - output.txt ***\n"
         << "*** Goodbye. ***";
}
