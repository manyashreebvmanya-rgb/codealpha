#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int id;
    char name[30];
    float marks;
};

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main()
{
    int choice;

    while(1)
    {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
}

// Add Student
void addStudent()
{
    struct Student s;
    FILE *fp = fopen("student.dat", "ab");

    printf("Enter ID: ");
    scanf("%d", &s.id);

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Student Added Successfully.\n");
}

// Display Students
void displayStudents()
{
    struct Student s;
    FILE *fp = fopen("student.dat", "rb");

    if(fp == NULL)
    {
        printf("No Records Found.\n");
        return;
    }

    printf("\n----- Student Records -----\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("ID: %d\n", s.id);
        printf("Name: %s\n", s.name);
        printf("Marks: %.2f\n", s.marks);
        printf("--------------------------\n");
    }

    fclose(fp);
}

// Search Student
void searchStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("student.dat", "rb");

    if(fp == NULL)
    {
        printf("No Records Found.\n");
        return;
    }

    printf("Enter Student ID to Search: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("\nStudent Found\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Student Not Found.\n");

    fclose(fp);
}

// Update Student
void updateStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("student.dat", "rb+");

    if(fp == NULL)
    {
        printf("No Records Found.\n");
        return;
    }

    printf("Enter Student ID to Update: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id == id)
        {
            printf("Enter New Name: ");
            scanf("%s", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);

            printf("Record Updated Successfully.\n");
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Student Not Found.\n");

    fclose(fp);
}

// Delete Student
void deleteStudent()
{
    struct Student s;
    int id, found = 0;

    FILE *fp = fopen("student.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if(fp == NULL)
    {
        printf("No Records Found.\n");
        return;
    }

    printf("Enter Student ID to Delete: ");
    scanf("%d", &id);

    while(fread(&s, sizeof(s), 1, fp))
    {
        if(s.id != id)
        {
            fwrite(&s, sizeof(s), 1, temp);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if(found)
        printf("Student Deleted Successfully.\n");
    else
        printf("Student Not Found.\n");
}