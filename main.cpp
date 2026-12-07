#include <iostream>
#include <fstream>
using namespace std;

const int MAX_STUDENTS = 50;
const int SUBJECTS = 5;
const int PASS_MARKS = 40;
const int MAX_GRACE = 5;

struct Subject
{
    char name[30];
    int internalMarks;
    int externalMarks;
    int graceMarks;
    int totalMarks;
    int passed;
};

struct Student
{
    int rollNo;
    char name[50];

    Subject subject[SUBJECTS];

    int totalMarks;
    float percentage;

    char grade;
    char division[20];

    int passed;
    int graceApplied;
};

Student students[MAX_STUDENTS];
int studentCount;


// Input function with invalid-input and EOF handling

int readInteger(const char message[], int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << message;

        if (!(cin >> value))
        {
            if (cin.eof())
                return -1;

            cout << "Invalid input. Enter a number.\n";

            cin.clear();
            cin.ignore(10000, '\n');

            continue;
        }

        cin.ignore(10000, '\n');

        if (value >= minimum && value <= maximum)
            return value;

        cout << "Enter value between "
             << minimum << " and " << maximum << ".\n";
    }
}


// Function template

template <class T>
T findHighest(T values[], int size)
{
    T highest = values[0];

    for (int i = 1; i < size; i++)
    {
        if (values[i] > highest)
            highest = values[i];
    }

    return highest;
}


// OVERLOADED FUNCTION 1

void computeResult(Subject &s)
{
    s.totalMarks = s.internalMarks
                 + s.externalMarks
                 + s.graceMarks;

    if (s.totalMarks >= PASS_MARKS)
        s.passed = 1;
    else
        s.passed = 0;
}


// OVERLOADED FUNCTION 2

void computeResult(Student &s)
{
    int failedSubjects = 0;
    int failedIndex = -1;

    // Calculate subject results

    for (int i = 0; i < SUBJECTS; i++)
    {
        computeResult(s.subject[i]);

        if (s.subject[i].passed == 0)
        {
            failedSubjects++;
            failedIndex = i;
        }
    }

    // Apply grace marks only once

    if (s.graceApplied == 0 && failedSubjects == 1)
    {
        int needed = PASS_MARKS -
                     s.subject[failedIndex].totalMarks;

        if (needed >= 1 && needed <= MAX_GRACE)
        {
            s.subject[failedIndex].graceMarks = needed;

            s.graceApplied = 1;

            computeResult(s.subject[failedIndex]);
        }
    }

    // Calculate total and overall result

    s.totalMarks = 0;
    s.passed = 1;

    for (int i = 0; i < SUBJECTS; i++)
    {
        computeResult(s.subject[i]);

        s.totalMarks += s.subject[i].totalMarks;

        if (s.subject[i].passed == 0)
            s.passed = 0;
    }

    s.percentage =
        (float)s.totalMarks / 500 * 100;


    // Grade and division

    if (s.passed == 0)
    {
        s.grade = 'F';

        const char text[] = "Fail";

        int i = 0;

        while (text[i] != '\0')
        {
            s.division[i] = text[i];
            i++;
        }

        s.division[i] = '\0';
    }

    else if (s.percentage >= 75)
    {
        s.grade = 'A';

        const char text[] = "Distinction";

        int i = 0;

        while (text[i] != '\0')
        {
            s.division[i] = text[i];
            i++;
        }

        s.division[i] = '\0';
    }

    else if (s.percentage >= 60)
    {
        s.grade = 'B';

        const char text[] = "First";

        int i = 0;

        while (text[i] != '\0')
        {
            s.division[i] = text[i];
            i++;
        }

        s.division[i] = '\0';
    }

    else if (s.percentage >= 50)
    {
        s.grade = 'C';

        const char text[] = "Second";

        int i = 0;

        while (text[i] != '\0')
        {
            s.division[i] = text[i];
            i++;
        }

        s.division[i] = '\0';
    }

    else
    {
        s.grade = 'D';

        const char text[] = "Third";

        int i = 0;

        while (text[i] != '\0')
        {
            s.division[i] = text[i];
            i++;
        }

        s.division[i] = '\0';
    }
}


// Display student result

void displayStudent(ostream &out, Student &s)
{
    out << "\n------------------------------\n";

    out << "Roll Number: " << s.rollNo << "\n";
    out << "Student Name: " << s.name << "\n";

    out << "\nSubject-wise Result:\n";

    for (int i = 0; i < SUBJECTS; i++)
    {
        out << "\nSubject: " << s.subject[i].name << "\n";

        out << "Internal Marks: "
            << s.subject[i].internalMarks << "\n";

        out << "External Marks: "
            << s.subject[i].externalMarks << "\n";

        out << "Grace Marks: "
            << s.subject[i].graceMarks << "\n";

        out << "Total Marks: "
            << s.subject[i].totalMarks << "/100\n";

        if (s.subject[i].passed == 1)
            out << "Status: PASS\n";
        else
            out << "Status: FAIL\n";
    }

    out << "\nTotal Marks: " << s.totalMarks << "/500\n";

    out << "Percentage: " << s.percentage << "%\n";

    out << "Grade: " << s.grade << "\n";

    out << "Division: " << s.division << "\n";

    if (s.passed == 1)
        out << "Overall Result: PASS\n";
    else
        out << "Overall Result: FAIL\n";

    out << "------------------------------\n";
}


// OVERLOADED FUNCTION 3

void computeResult()
{
    int totals[MAX_STUDENTS];

    float percentages[MAX_STUDENTS];

    // Calculate all student results

    for (int i = 0; i < studentCount; i++)
    {
        computeResult(students[i]);

        totals[i] = students[i].totalMarks;

        percentages[i] = students[i].percentage;
    }

    // Find highest marks and percentage

    int highestTotal =
        findHighest(totals, studentCount);

    float highestPercentage =
        findHighest(percentages, studentCount);


    // Display complete result

    cout << "\n========== CLASS RESULT ==========\n";

    for (int i = 0; i < studentCount; i++)
    {
        displayStudent(cout, students[i]);
    }


    // Identify joint toppers

    cout << "\nHighest Total Marks: "
         << highestTotal << "\n";

    cout << "Highest Percentage: "
         << highestPercentage << "%\n";

    cout << "\nClass Topper(s):\n";

    int topperCount = 0;

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].percentage == highestPercentage)
        {
            cout << students[i].name
                 << " (Roll Number: "
                 << students[i].rollNo << ")\n";

            topperCount++;
        }
    }

    if (topperCount > 1)
        cout << "These students are joint toppers.\n";


    // Save result in file

    ofstream fout("result.txt");

    if (!fout)
    {
        cout << "Error creating result.txt\n";
        return;
    }

    fout << "STUDENT RESULT SHEET\n";

    fout << "Number of Students: "
         << studentCount << "\n";

    for (int i = 0; i < studentCount; i++)
    {
        displayStudent(fout, students[i]);
    }

    fout << "\nHighest Total Marks: "
         << highestTotal << "\n";

    fout << "Highest Percentage: "
         << highestPercentage << "%\n";

    fout << "Class Topper(s):\n";

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].percentage == highestPercentage)
        {
            fout << students[i].name
                 << " (Roll Number: "
                 << students[i].rollNo << ")\n";
        }
    }

    if (topperCount > 1)
        fout << "These students are joint toppers.\n";

    fout.close();

    cout << "\nResult saved successfully in result.txt\n";
}


// MAIN FUNCTION

int main()
{
    cout << "===== STUDENT RESULT PROCESSING SYSTEM =====\n";

    studentCount = readInteger(
        "Enter number of students (1-50): ",
        1, MAX_STUDENTS
    );

    if (studentCount == -1)
    {
        cout << "Input ended unexpectedly.\n";
        return 0;
    }

    for (int i = 0; i < studentCount; i++)
    {
        cout << "\nEnter details of Student "
             << i + 1 << "\n";

        students[i].rollNo =
            readInteger("Enter roll number: ", 1, 1000000);

        if (students[i].rollNo == -1)
            return 0;

        cout << "Enter student name: ";

        if (!cin.getline(students[i].name, 50))
        {
            cout << "Input ended unexpectedly.\n";
            return 0;
        }

        students[i].graceApplied = 0;

        for (int j = 0; j < SUBJECTS; j++)
        {
            cout << "\nSubject " << j + 1 << "\n";

            cout << "Enter subject name: ";

            if (!cin.getline(students[i].subject[j].name, 30))
            {
                cout << "Input ended unexpectedly.\n";
                return 0;
            }

            students[i].subject[j].internalMarks =
                readInteger("Enter internal marks (0-30): ", 0, 30);

            if (students[i].subject[j].internalMarks == -1)
                return 0;

            students[i].subject[j].externalMarks =
                readInteger("Enter external marks (0-70): ", 0, 70);

            if (students[i].subject[j].externalMarks == -1)
                return 0;

            students[i].subject[j].graceMarks = 0;
            students[i].subject[j].totalMarks = 0;
            students[i].subject[j].passed = 0;
        }
    }

    computeResult();

    return 0;
}