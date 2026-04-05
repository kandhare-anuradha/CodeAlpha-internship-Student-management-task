#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    float marks;
    char name[50];
};

void addStudent();
void displayStudents();
void searchStudent();
void deleteStudent();
void updateStudent();

int main() {
    int choice;

    while (1) {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n2. Display Students\n3. Search Student\n4. Delete Student\n5. Update Student\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: printf("Exiting...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void addStudent() {
    struct Student s;
    FILE *fp = fopen("student.dat", "ab");
    if (!fp) { printf("Cannot open file!\n"); return; }

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);
    fflush(stdin); // clear input buffer

    printf("Enter Name: ");
    scanf("%49s", s.name); // simple name input
    fflush(stdin);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);
    printf("Student Added!\n");
}

void displayStudents() {
    struct Student s;
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { printf("No Records Found!\n"); return; }

    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("Roll: %d\nName: %s\nMarks: %.2f\n", s.roll, s.name, s.marks);
        printf("----------------------\n");
    }
    fclose(fp);
}

void searchStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { printf("No Records Found!\n"); return; }

    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) {
            printf("Student Found: Roll %d, Name %s, Marks %.2f\n", s.roll, s.name, s.marks);
            found = 1; break;
        }
    }

    if (!found) printf("Student Not Found!\n");
    fclose(fp);
}

void deleteStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { printf("No Records Found!\n"); return; }

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) { printf("Cannot create temp file!\n"); fclose(fp); return; }

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) { found = 1; continue; }
        fwrite(&s, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);
    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found) printf("Deleted Successfully!\n");
    else printf("Student Not Found!\n");
}

void updateStudent() {
    struct Student s;
    int roll, found = 0;
    FILE *fp = fopen("student.dat", "rb");
    if (!fp) { printf("No Records Found!\n"); return; }

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) { printf("Cannot create temp file!\n"); fclose(fp); return; }

    printf("Enter Roll Number to Update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.roll == roll) {
            found = 1;
            printf("Enter New Name: ");
            scanf("%49s", s.name);
            printf("Enter New Marks: ");
            scanf("%f", &s.marks);
        }
        fwrite(&s, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);
    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found) printf("Updated Successfully!\n");
    else printf("Student Not Found!\n");
}
