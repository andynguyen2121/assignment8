/*
    Name: Andy Nguyen
    Date: 6/21/26
    Course: COSC 1437 C++ Programming Fundamentals II
    Desc: Chapter 8 Lab - Arrays and Strings
*/

#include <iostream>
#include <iomanip>
#include <cstring>

using namespace std;

// part 1
const int MAX_STUDENTS = 10;
const int NUM_TESTS = 4;

char names[MAX_STUDENTS][31];
int scores[MAX_STUDENTS][NUM_TESTS];
double averages[MAX_STUDENTS];
char grades[MAX_STUDENTS];

// function prototypes
void readRoster(char names[][31], int scores[][NUM_TESTS], int& count);
void calcAverages(const int scores[][NUM_TESTS], double averages[], char grades[], int count);
void sortRoster(char names[][31], int scores[][NUM_TESTS], double averages[], char grades[], int count);
int searchRoster(const char names[][31], int count, const char target[]);
void printRoster(const char names[][31], const int scores[][NUM_TESTS], const double averages[], const char grades[], int count);
void printStats(const double averages[], int count);

// part 2
// readRoster
void readRoster(char names[][31], int scores[][NUM_TESTS], int& count) {
    cout << "Enter the number of students (1-10): ";

    while (true) {

        cin >> count;

        if (cin.fail() || count < 1 || count > MAX_STUDENTS) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Not a valid number of students, Enter 1-10: ";
        }
        else {
            cin.ignore();
            break;
        }
    }

    for (int i = 0; i < count; i++) {
        cout << "Enter name for student #" << (i + 1) << ": ";
        cin.getline(names[i], 31);

        cout << "Enter 4 test scores: ";
        for (int j = 0; j < NUM_TESTS; j++) {
            while (!(cin >> scores[i][j]) || scores[i][j] < 0 || scores[i][j] > 100) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Not a valid score, enter a number 0-100: ";
            }
        }
        cin.ignore();
    }
}

// calcAverages
void calcAverages(const int scores[][NUM_TESTS], double averages[], char grades[], int count) {
    for (int i = 0; i < count; i++) {
        int sum = 0;
        for (int j = 0; j < NUM_TESTS; j++) {
            sum += scores[i][j];
        }

        averages[i] = sum / 4.0;

        if (averages[i] >= 90) {
            grades[i] = 'A';
        }
        else if (averages[i] >= 80) {
            grades[i] = 'B';
        }
        else if (averages[i] >= 70) {
            grades[i] = 'C';
        }
        else if (averages[i] >= 60) {
            grades[i] = 'D';
        }
        else {
            grades[i] = 'F';
        }
    }
}

// sortRoster
void sortRoster(char names[][31], int scores[][NUM_TESTS], double averages[], char grades[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < count; j++) {
            if (strcmp(names[j], names[minIndex]) < 0) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            char tempName[31];

            strcpy(tempName, names[i]);
            strcpy(names[i], names[minIndex]);
            strcpy(names[minIndex], tempName);

            for (int k = 0; k < NUM_TESTS; k++) {
                int tempScore = scores[i][k];
                scores[i][k] = scores[minIndex][k];
                scores[minIndex][k] = tempScore;
            }

            double tempAvg = averages[i];
            averages[i] = averages[minIndex];
            averages[minIndex] = tempAvg;

            char tempGrade = grades[i];
            grades[i] = grades[minIndex];
            grades[minIndex] = tempGrade;
        }
    }
}

// searchRoster
int searchRoster(const char names[][31], int count, const char target[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(names[i], target) == 0) {
            return i;
        }
    }

    return -1;
}

// printRoster
void printRoster(const char names[][31], const int scores[][NUM_TESTS], const double averages[], const char grades[], int count) {
    cout << left << setw(10) << "Name"
         << setw(8) << "Test 1"
         << setw(8) << "Test 2"
         << setw(8) << "Test 3"
         << setw(8) << "Test 4"
         << setw(10) << "Average"
         << "Grade" << endl;

    cout << "------------------------------" << endl;

    for (int i = 0; i < count; i++) {
        cout << left << setw(10) << names[i];

        for (int j = 0; j < NUM_TESTS; j++) {
            cout << setw(8) << scores[i][j];
        }

        cout << setw(10) << fixed << setprecision(2) << averages[i] << grades[i] << endl;
    }
}

// printStats
void printStats(const double averages[], int count) {
    if (count == 0) {
        cout << "There is no data" << endl;
        return;
    }

    double local[MAX_STUDENTS];

    for (int i = 0; i < count; i++) {
        local[i] = averages[i];
    }

    for (int i = count; i < MAX_STUDENTS; i++) {
        local[i] = 0;
    }

    double high = local[0];
    double low = local[0];
    double sum = 0;

    for (auto value : local) {
        sum += value;

        if (value != 0 || count == MAX_STUDENTS) {
            
            if (value > high) {
                high = value;
            }

            if (value < low) {
                low = value;
            }
        }

    }

    cout << "Class high average: " << high << endl;
    cout << "Class low average: " << low << endl;
    cout << "Class average: " << (sum / count) << endl;
}


// part 3
int main() {
    int count = 0;
    int choice = 0;

    while (choice != 7) {
        cout << "===== Roster Report Menu =====" << endl;
        cout << "1. Load roster (enter data)" << endl;
        cout << "2. Calculate averages and grades" << endl;
        cout << "3. Sort roster alphabetically" << endl;
        cout << "4. Search for a student" << endl;
        cout << "5. Print roster" << endl;
        cout << "6. Print class statistics" << endl;
        cout << "7. Quit" << endl;
        cout << "Enter Choice: ";

        while (!(cin >> choice) || choice < 1 || choice > 7) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Not valid, enter 1-7: ";
        }
        cin.ignore();

        if (choice == 1) {
            readRoster(names, scores, count);
        }
        else if (choice == 2) {
            calcAverages(scores, averages, grades, count);
        }
        else if (choice == 3) {
            sortRoster(names, scores, averages, grades, count);
        }
        else if (choice == 4) {
            char target[31];

            cout << "Enter name to search: ";
            cin.getline(target, 31);

            int index = searchRoster(names, count, target);
            if (index == -1) {
                cout << "Couldn't find student" << endl;
            }
            else {
                cout << "Student found at index " << index << endl;
            }
        }
        else if (choice == 5) {
            printRoster(names, scores, averages, grades, count);
        }
        else if (choice == 6) {
            printStats(averages, count);
        }
    }

    return 0;

    /* Input and Output
    
    @andynguyen2121 ➜ /workspaces/assignment8 (main) $ g++ Chapter8Lab.cpp 
    @andynguyen2121 ➜ /workspaces/assignment8 (main) $ ./a.out 
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 1
    Enter the number of students (1-10): 2
    Enter name for student #1: Andy
    Enter 4 test scores: 100
    90
    80
    70
    Enter name for student #2: Nguyen
    Enter 4 test scores: 70
    65
    60
    55
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 2
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 3
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 4
    Enter name to search: Andy
    Student found at index 0
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 5
    Name      Test 1  Test 2  Test 3  Test 4  Average   Grade
    ------------------------------
    Andy      100     90      80      70      85.00     B
    Nguyen    70      65      60      55      62.50     D
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 6
    Class high average: 85.00
    Class low average: 62.50
    Class average: 73.75
    ===== Roster Report Menu =====
    1. Load roster (enter data)
    2. Calculate averages and grades
    3. Sort roster alphabetically
    4. Search for a student
    5. Print roster
    6. Print class statistics
    7. Quit
    Enter Choice: 7
    @andynguyen2121 ➜ /workspaces/assignment8 (main) $ 

    */
}







