//File Name: main.cpp
//Authors: Kenneth Yeung
//E-Mail Addresses: kyeung7@go.pasadena.edu
//Assignment: Assignment 10 Chapter 6 Programming Project 3
//Description: Program takes input from file, gives a score of 0 if there are missing scores, and finds average
//Last Changed: March 23, 2023
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

// These are used to create the heading
const int NUMBER_OF_CHAR_TO_PRINT = 130;
const char CHARACTER_TO_PRINT = '-';
const char HEADING_CHARACTER_TO_PRINT = '=';
const string title = "Grade Book";

void printHeading();
// Function that prints heading
// I: None
// O: Heading

void printExplain();
// Function that prints explanation to what each output is
// I: None
// O: Explanation

void processData(ifstream& infile, ofstream& outfile);
// Function to process data and output data
// I: Input file
// O: Data from input and average scores

void printLine(const string& line);
// Function that prints a line
// I: None
// O: A line

int main()
{
    ifstream infile;
    ofstream outfile;
    char ans;

    // Do-while to ask if user wants to repeat program
    do
    {
        //Open files
        infile.open("gradeBook.txt");
        outfile.open("outFile.dat");

        // Call functions
        printHeading();
        printExplain();
        processData(infile, outfile);

        // Close files
        infile.close();
        outfile.close();
        cout << "Do you want to repeat program? (y/n)" << endl;
        cin >> ans;
    } while (ans == 'y' || ans =='Y');

    return 0;
}

// Function that prints heading
void printHeading()
{
    string printLine(NUMBER_OF_CHAR_TO_PRINT, CHARACTER_TO_PRINT);// Create a line of characters to print
    printLine += "\n"; // Adding endl to the end of this line
    string printLineHeadingFirstAndLast((NUMBER_OF_CHAR_TO_PRINT - title.length()) / 2, HEADING_CHARACTER_TO_PRINT);
    string headingLine = "\n" + printLineHeadingFirstAndLast + title + printLineHeadingFirstAndLast + '\n';
    cout << headingLine;
}

// Function that prints explanation to what each output is
void printExplain()
{
    cout << setw(12) << "First Name" << setw(12) << "Last Name"; // Print the column headers for first and last name
    for (int i = 0; i < 10; i++) // For-loop to print out quiz number
    {
        cout << setw(8) << "Quiz " << i + 1;
    }
    cout << setw(12) << "Average" << endl; // Print column header for average
    printLine(""); // Print line under
}

// Function to process data and output data
void processData(ifstream& infile, ofstream& outfile)
{
    string line, firstName, lastName;
    int score, sum;
    double average;

    while (getline(infile, line)) // While-loop to read file
    {
        // Use a stringstream to extract values from the line
        stringstream ss(line);
        ss >> lastName >> firstName;
        outfile << lastName << " " << firstName << " "; // Write the last name and first name to the output file
        cout << setw(8) << firstName << setw(14) << lastName; // Output the first name and last name to the console

        sum = 0;

        // For-loop to read the next 10 values in file
        for (int i = 0; i < 10; i++)
        {
            if (ss >> score) // Check if there are still values to read from the file
            {
                // If there is a value, add it to the sum and write it to the output file and console
                outfile << score << " ";
                cout << setw(9) << score;
                sum += score;
            }
            else
            {
                // If there are no more values, add a score of 0 to the sum and write it to the output file and console
                outfile << "0 ";
                cout << setw(9) << "0";
                sum += 0;
            }
        }

        // Calculate the average score and write it to the output file and console
        average = (double)(sum) / 10;
        outfile << average << endl;
        cout << setw(12) << average << endl;
        printLine(""); // Print line under
    }
}

// Function that prints a line
void printLine(const string& line)
{
    string printLine(NUMBER_OF_CHAR_TO_PRINT, CHARACTER_TO_PRINT);
    cout << line << printLine << endl;
}

/*
============================================================Grade Book============================================================
  First Name   Last Name   Quiz 1   Quiz 2   Quiz 3   Quiz 4   Quiz 5   Quiz 6   Quiz 7   Quiz 8   Quiz 9   Quiz 10   Average
----------------------------------------------------------------------------------------------------------------------------------
   line_         test_       10       20       30       40       50       60       70       80       90      100        55
   Betty         Price       40       50       60       70       60       50       40       30       60       90        55
    John          Good       60       70       80       90       50       60       90       90      100       90        78
 Charles         Smith       70       80       90       60       70       60       80       90       90       90        78
    Ward   Spangenberg       70       70       80       90       70       80       90       80       70       60        76
----------------------------------------------------------------------------------------------------------------------------------
Do you want to repeat program? (y/n)
y
============================================================Grade Book============================================================
  First Name   Last Name   Quiz 1   Quiz 2   Quiz 3   Quiz 4   Quiz 5   Quiz 6   Quiz 7   Quiz 8   Quiz 9   Quiz 10   Average
----------------------------------------------------------------------------------------------------------------------------------
   line_         test_       10       20       30       40       50       60       70       80       90      100        55
   Betty         Price       40       50       60       70       60       50       40       30       60       90        55
    John          Good       60       70       80       90       50       60       90       90      100       90        78
 Charles         Smith       70       80       90       60       70       60       80       90       90       90        78
    Ward   Spangenberg       70       70       80       90       70       80       90       80       70       60        76
----------------------------------------------------------------------------------------------------------------------------------
Do you want to repeat program? (y/n)
n

Process finished with exit code 0

 */