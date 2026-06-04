#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float marks;
};

// Function to add student
void addStudent() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "ab");

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);

    printf("Enter Student Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Student Record Added Successfully!\n");
}

// Function to display all students
void displayStudents() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("No Records Found!\n");
        return;
    }

    printf("\n===== STUDENT RECORDS =====\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nStudent ID   : %d", s.id);
        printf("\nStudent Name : %s", s.name);
        printf("\nMarks        : %.2f\n", s.marks);
    }

    fclose(fp);
}

// Function to search student
void searchStudent() {
    FILE *fp;
    struct Student s;
    int id, found = 0;

    fp = fopen("student.dat", "rb");

    printf("\nEnter Student ID to Search: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            printf("\nRecord Found!\n");
            printf("ID    : %d\n", s.id);
            printf("Name  : %s\n", s.name);
            printf("Marks : %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Student Record Not Found!\n");
}

// Function to update student
void updateStudent() {
    FILE *fp;
    struct Student s;
    int id, found = 0;

    fp = fopen("student.dat", "rb+");

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {

            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            printf("Record Updated Successfully!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Student Record Not Found!\n");
}

// Function to delete student
void deleteStudent() {
    FILE *fp, *temp;
    struct Student s;
    int id, found = 0;

    fp = fopen("student.dat", "rb");
    temp = fopen("temp.dat", "wb");

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id != id) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found)
        printf("Record Deleted Successfully!\n");
    else
        printf("Student Record Not Found!\n");
}

int main() {
    int choice;

    while (1) {

        printf("\n==============================");
        printf("\n STUDENT MANAGEMENT SYSTEM");
        printf("\n==============================");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Update Student");
        printf("\n5. Delete Student");
        printf("\n6. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("Exiting Program...\n");
                exit(0);

            default:
                printf("Invalid Choice! Please Try Again.\n");
        }
    }

    return 0;
}