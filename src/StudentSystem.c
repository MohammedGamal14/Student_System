#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    int id;
    char name[50];
    int age;
    float gpa;
};

struct node {
    struct student data;
    struct node *next;
};

struct node *head = NULL;

void addStudent() {
    struct student newStudent;

    printf("Enter student ID: ");
    fflush(stdout);
    scanf("%d", &newStudent.id);

    struct node *temp = head;
    while (temp != NULL) {
        if (temp->data.id == newStudent.id) {
            printf("Student with this ID already exists! (%d)\n", newStudent.id);
            return;
        }
        temp = temp->next;
    }

    printf("Enter student name: ");
    fflush(stdout);
    scanf(" %[^\n]", newStudent.name);

    printf("Enter student age: ");
    fflush(stdout);
    scanf("%d", &newStudent.age);

    printf("Enter student GPA: ");
    fflush(stdout);
    scanf("%f", &newStudent.gpa);

    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = newStudent;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct node *last = head;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = newNode;
    }

    printf("Student added successfully!\n");
    printf("====================================\n");
}

void displayStudents() {
    if (head == NULL) {
        printf("No students in the system!\n");
        return;
    }

    printf("\nStudent List:\n");
    printf("ID\tName\t\tAge\tGPA\n");
    printf("--------------------------------\n");

    struct node *current = head;
    while (current != NULL) {
        printf("%d\t%s\t%d\t%.2f\n",
               current->data.id,
               current->data.name,
               current->data.age,
               current->data.gpa);
        current = current->next;
    }
}

void searchStudentByID() {
    int id;
    printf("Enter student ID to search: ");
    fflush(stdout);
    scanf("%d", &id);

    struct node *current = head;
    while (current != NULL) {
        if (current->data.id == id) {
            printf("\nStudent Found:\n");
            printf("ID: %d\n", current->data.id);
            printf("Name: %s\n", current->data.name);
            printf("Age: %d\n", current->data.age);
            printf("GPA: %.2f\n", current->data.gpa);
            return;
        }
        current = current->next;
    }

    printf("Student with ID %d not found!\n", id);
}

void updateStudent() {
    int id;
    printf("Enter student ID to update: ");
    fflush(stdout);
    scanf("%d", &id);

    struct node *current = head;
    while (current != NULL) {
        if (current->data.id == id) {
            printf("Enter new name: ");
            fflush(stdout);
            scanf(" %[^\n]", current->data.name);

            printf("Enter new age: ");
            fflush(stdout);
            scanf("%d", &current->data.age);

            printf("Enter new GPA: ");
            fflush(stdout);
            scanf("%f", &current->data.gpa);

            printf("Student information updated successfully!\n");
            return;
        }
        current = current->next;
    }

    printf("Student with ID %d not found!\n", id);
}

void deleteStudent() {
    int id;
    printf("Enter student ID to delete: ");
    fflush(stdout);
    scanf("%d", &id);

    struct node *current = head;
    struct node *prev = NULL;

    while (current != NULL) {
        if (current->data.id == id) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            printf("Student deleted successfully!\n");
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("Student with ID %d not found!\n", id);
}

void calculateAverageGPA() {
    if (head == NULL) {
        printf("No students in the system!\n");
        return;
    }

    float sum = 0;
    int count = 0;
    struct node *current = head;

    while (current != NULL) {
        sum += current->data.gpa;
        count++;
        current = current->next;
    }

    printf("Average GPA: %.2f\n", sum / count);
}

void searchHighestGPA() {
    if (head == NULL) {
        printf("No students in the system!\n");
        return;
    }

    struct node *current = head;
    struct node *highest = head;

    while (current != NULL) {
        if (current->data.gpa > highest->data.gpa) {
            highest = current;
        }
        current = current->next;
    }

    printf("Student with highest GPA:\n");
    printf("ID: %d\n", highest->data.id);
    printf("Name: %s\n", highest->data.name);
    printf("Age: %d\n", highest->data.age);
    printf("GPA: %.2f\n", highest->data.gpa);
}

int main() {
    int choice;
    do {
        printf("\nStudent Management System\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Information\n");
        printf("5. Delete Student\n");
        printf("6. Calculate Average GPA\n");
        printf("7. Find Student with Highest GPA\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        fflush(stdout);
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudentByID(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: calculateAverageGPA(); break;
            case 7: searchHighestGPA(); break;
            case 8: printf("Exiting program...\n"); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 8);

    struct node *current = head;
    while (current != NULL) {
        struct node *temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}


