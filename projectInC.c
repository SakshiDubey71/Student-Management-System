
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_STUDENTS 500
#define NAME_LENGTH 50
#define FILE_NAME "students.dat"

typedef struct
{
    int id;
    char name[NAME_LENGTH];
    float marks;
} Student;

/* Function declarations */
void loadStudents(Student students[], int *count);
void saveStudents(const Student students[], int count);
int findStudentById(const Student students[], int count, int id);
void addStudent(Student students[], int *count);
void displayStudents(const Student students[], int count);
void searchStudent(const Student students[], int count);
void updateStudent(Student students[], int count);
void deleteStudent(Student students[], int *count);
void sortStudents(Student students[], int count);
int readInteger(const char *message);
float readMarks(const char *message);
void readName(const char *message, char name[], int size);

/* Main function */
int main(void)
{
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    loadStudents(students, &count);

    do
    {
        printf("\n========== STUDENT MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Sort Students By Marks\n");
        printf("0. Exit\n");

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addStudent(students, &count);
                break;

            case 2:
                displayStudents(students, count);
                break;

            case 3:
                searchStudent(students, count);
                break;

            case 4:
                updateStudent(students, count);
                break;

            case 5:
                deleteStudent(students, &count);
                break;

            case 6:
                sortStudents(students, count);
                break;

            case 0:
                saveStudents(students, count);
                printf("\nThank you! Program closed successfully.\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}

/* Read an integer safely */
int readInteger(const char *message)
{
    char input[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Please restart the program.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (end == input || *end != '\0' ||
            errno == ERANGE || value < 0 || value > 2147483647L)
        {
            printf("Please enter a valid positive integer.\n");
            continue;
        }

        return (int)value;
    }
}

/* Read and validate marks */
float readMarks(const char *message)
{
    char input[100];
    char *end;
    float marks;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Please restart the program.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        marks = strtof(input, &end);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
        {
            end++;
        }

        if (end == input || *end != '\0' || errno == ERANGE ||
            marks < 0 || marks > 100 || marks != marks)
        {
            printf("Marks must be a valid number between 0 and 100.\n");
            continue;
        }

        return marks;
    }
}

/* Read a student's name */
void readName(const char *message, char name[], int size)
{
    while (1)
    {
        printf("%s", message);

        if (fgets(name, size, stdin) == NULL)
        {
            printf("\nInput ended. Please restart the program.\n");
            exit(EXIT_FAILURE);
        }

        size_t length = strlen(name);

        if (length > 0 && name[length - 1] == '\n')
        {
            name[length - 1] = '\0';
        }
        else
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard extra characters */
            }

            printf("Name is too long. Please try again.\n");
            continue;
        }

        if (strlen(name) == 0)
        {
            printf("Name cannot be empty.\n");
            continue;
        }

        return;
    }
}

/* Load saved records from file */
void loadStudents(Student students[], int *count)
{
    FILE *file = fopen(FILE_NAME, "rb");

    if (file == NULL)
    {
        printf("No previous student records found. Starting fresh.\n");
        return;
    }

    while (*count < MAX_STUDENTS &&
           fread(&students[*count], sizeof(Student), 1, file) == 1)
    {
        (*count)++;
    }

    fclose(file);

    printf("%d student record(s) loaded successfully.\n", *count);
}

/* Save records to file */
void saveStudents(const Student students[], int count)
{
    FILE *file = fopen(FILE_NAME, "wb");

    if (file == NULL)
    {
        printf("Error: Could not save student records.\n");
        return;
    }

    size_t saved = fwrite(students, sizeof(Student), count, file);

    if (saved != (size_t)count)
    {
        printf("Error: Some records could not be saved.\n");
    }
    else
    {
        printf("Student records saved successfully.\n");
    }

    fclose(file);
}

/* Find a student by ID */
int findStudentById(const Student students[], int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

/* Add a new student */
void addStudent(Student students[], int *count)
{
    if (*count >= MAX_STUDENTS)
    {
        printf("Student limit reached.\n");
        return;
    }

    int id = readInteger("Enter student ID: ");

    if (id == 0)
    {
        printf("Student ID must be greater than zero.\n");
        return;
    }

    if (findStudentById(students, *count, id) != -1)
    {
        printf("This student ID already exists.\n");
        return;
    }

    students[*count].id = id;

    readName("Enter student name: ",
             students[*count].name,
             NAME_LENGTH);

    students[*count].marks = readMarks("Enter marks (0-100): ");

    (*count)++;

    saveStudents(students, *count);

    printf("Student added successfully!\n");
}

/* Display all students */
void displayStudents(const Student students[], int count)
{
    if (count == 0)
    {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n%-10s %-25s %-10s %-10s\n",
           "ID", "NAME", "MARKS", "RESULT");

    printf("----------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-10d %-25s %-10.2f %-10s\n",
               students[i].id,
               students[i].name,
               students[i].marks,
               students[i].marks >= 40 ? "PASS" : "FAIL");
    }
}

/* Search for a student */
void searchStudent(const Student students[], int count)
{
    int id = readInteger("Enter student ID to search: ");

    int index = findStudentById(students, count, id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent Found!\n");
    printf("ID: %d\n", students[index].id);
    printf("Name: %s\n", students[index].name);
    printf("Marks: %.2f\n", students[index].marks);
}

/* Update student details */
void updateStudent(Student students[], int count)
{
    int id = readInteger("Enter student ID to update: ");

    int index = findStudentById(students, count, id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    printf("Current name: %s\n", students[index].name);
    printf("Current marks: %.2f\n", students[index].marks);

    readName("Enter new name: ",
             students[index].name,
             NAME_LENGTH);

    students[index].marks = readMarks("Enter new marks (0-100): ");

    saveStudents(students, count);

    printf("Student updated successfully!\n");
}

/* Delete a student */
void deleteStudent(Student students[], int *count)
{
    int id = readInteger("Enter student ID to delete: ");

    int index = findStudentById(students, *count, id);

    if (index == -1)
    {
        printf("Student not found.\n");
        return;
    }

    for (int i = index; i < *count - 1; i++)
    {
        students[i] = students[i + 1];
    }

    (*count)--;

    saveStudents(students, *count);

    printf("Student deleted successfully!\n");
}

/* Sort students by marks using bubble sort */
void sortStudents(Student students[], int count)
{
    if (count == 0)
    {
        printf("No records to sort.\n");
        return;
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (students[j].marks < students[j + 1].marks)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    saveStudents(students, count);

    printf("Students sorted by marks (highest to lowest).\n");
    displayStudents(students, count);
}
