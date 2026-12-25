/*
 * Student Marks Analysis System using Arrays
 * Course: 26GE005 - Problem Solving Using C
 * Project No. 2 (Module 1)
 */

#include <stdio.h>

#define MAX_STUDENTS 50
#define SUBJECTS 5

int readMarks(int marks[][SUBJECTS], int n);
int calculateTotal(int marks[], int subjects);
float calculateAverage(int total, int subjects);
int findHighest(int marks[], int subjects);
int findLowest(int marks[], int subjects);
int isPass(int marks[], int subjects);
char calculateGrade(float average, int pass);
void displayReport(int marks[][SUBJECTS], int n);

int main(void)
{
    int n, marks[MAX_STUDENTS][SUBJECTS];

    printf("=====================================\n");
    printf("     STUDENT MARKS ANALYSIS SYSTEM\n");
    printf("=====================================\n");

    printf("Enter number of students (1-%d): ", MAX_STUDENTS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STUDENTS) {
        printf("Invalid number of students.\n");
        return 1;
    }

    if (!readMarks(marks, n)) {
        printf("Input error. Please run the program again and enter integers.\\n");
        return 1;
    }
    displayReport(marks, n);

    return 0;
}

int readMarks(int marks[][SUBJECTS], int n)
{
    int i, j;

    for (i = 0; i < n; i++) {
        printf("\nEnter marks for Student %d:\n", i + 1);

        for (j = 0; j < SUBJECTS; j++) {
            do {
                printf("Subject %d (0-100): ", j + 1);

                if (scanf("%d", &marks[i][j]) != 1) {
                    printf("Invalid input. Please enter an integer.\n");
                    return 0;
                }

                if (marks[i][j] < 0 || marks[i][j] > 100) {
                    printf("Marks must be between 0 and 100.\n");
                }
            } while (marks[i][j] < 0 || marks[i][j] > 100);
        }
    }
    return 1;
}

int calculateTotal(int marks[], int subjects)
{
    int i, total = 0;

    for (i = 0; i < subjects; i++) {
        total += marks[i];
    }

    return total;
}

float calculateAverage(int total, int subjects)
{
    return (float) total / subjects;
}

int findHighest(int marks[], int subjects)
{
    int i, highest = marks[0];

    for (i = 1; i < subjects; i++) {
        if (marks[i] > highest) {
            highest = marks[i];
        }
    }

    return highest;
}

int findLowest(int marks[], int subjects)
{
    int i, lowest = marks[0];

    for (i = 1; i < subjects; i++) {
        if (marks[i] < lowest) {
            lowest = marks[i];
        }
    }

    return lowest;
}

int isPass(int marks[], int subjects)
{
    int i;

    for (i = 0; i < subjects; i++) {
        if (marks[i] < 35) {
            return 0;
        }
    }

    return 1;
}

char calculateGrade(float average, int pass)
{
    if (!pass) return 'F';
    if (average >= 90) return 'A';
    if (average >= 80) return 'B';
    if (average >= 70) return 'C';
    if (average >= 60) return 'D';
    if (average >= 50) return 'E';
    return 'P';
}

void displayReport(int marks[][SUBJECTS], int n)
{
    int i, total, highest, lowest, pass;
    float average;
    char grade;

    printf("\n\n================ STUDENT REPORT ================\n");
    printf("Student  Total  Average  Highest  Lowest  Result  Grade\n");
    printf("-------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        total = calculateTotal(marks[i], SUBJECTS);
        average = calculateAverage(total, SUBJECTS);
        highest = findHighest(marks[i], SUBJECTS);
        lowest = findLowest(marks[i], SUBJECTS);
        pass = isPass(marks[i], SUBJECTS);
        grade = calculateGrade(average, pass);

        printf("%-8d %-6d %-8.2f %-8d %-7d %-7s %c\n",
               i + 1, total, average, highest, lowest,
               pass ? "PASS" : "FAIL", grade);
    }

    printf("=======================================================\n");
    printf("Pass rule: at least 35 marks in every subject.\n");
}
