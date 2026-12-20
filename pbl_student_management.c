#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure definition for Student Node
struct Student {
    int id;
    char name[50];
    float fees;
    int feePaid;       // 1 = Paid, 0 = Pending
    char course[10];   // DS, AI, ML, Web
    char result[15];   // Excellent, Good, Fail, Pending
    struct Student* next;
};

struct Student* head = NULL;
const char* DATA_FILE = "students_data.dat";

// Function Prototypes
int authenticate();
void loadFromFile();
void saveToFile();
void registerStudent();
void payFeesAndAllotCourse();
void declareResult();
void displayAllStudents();
void searchStudent();
void freeMemory();

int main() {
    if (!authenticate()) {
        printf("\n[ERROR] Authentication Failed! Exiting system...\n");
        return 0;
    }

    loadFromFile(); // Load existing records from persistent storage
    int choice;

    while (1) {
        printf("\n==============================================\n");
        printf("   INSTITUTE STUDENT DATA MANAGEMENT SYSTEM   \n");
        printf("==============================================\n");
        printf("1. Register New Student\n");
        printf("2. Pay Fees & Allot Course (DS/AI/ML/Web)\n");
        printf("3. Declare Student Result (Excellent/Good/Fail)\n");
        printf("4. Display All Registered Students\n");
        printf("5. Search Student by ID\n");
        printf("6. Save & Exit\n");
        printf("----------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerStudent();
                saveToFile();
                break;
            case 2:
                payFeesAndAllotCourse();
                saveToFile();
                break;
            case 3:
                declareResult();
                saveToFile();
                break;
            case 4:
                displayAllStudents();
                break;
            case 5:
                searchStudent();
                break;
            case 6:
                saveToFile();
                freeMemory();
                printf("\n[SUCCESS] All data saved persistently. Exiting...\n");
                return 0;
            default:
                printf("\n[INVALID] Please enter a valid option (1-6).\n");
        }
    }
    return 0;
}

// 1. User ID and Password Authentication
int authenticate() {
    char userId[20], password[20];
    int attempts = 3;

    printf("=== SYSTEM LOGIN ===\n");
    while (attempts > 0) {
        printf("Enter User ID: ");
        scanf("%s", userId);
        printf("Enter Password: ");
        scanf("%s", password);

        if (strcmp(userId, "admin") == 0 && strcmp(password, "admin123") == 0) {
            printf("\n[SUCCESS] Login Successful! Welcome, Admin.\n");
            return 1;
        } else {
            attempts--;
            printf("[FAILED] Invalid credentials. Attempts left: %d\n\n", attempts);
        }
    }
    return 0;
}

// 2. Load data from binary file into Linked List
void loadFromFile() {
    FILE* fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        return; // File doesn't exist yet
    }

    struct Student temp;
    while (fread(&temp, sizeof(struct Student) - sizeof(struct Student*), 1, fp)) {
        struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
        *newNode = temp;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            struct Student* curr = head;
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = newNode;
        }
    }
    fclose(fp);
}

// 3. Save Linked List data to binary file
void saveToFile() {
    FILE* fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("[ERROR] Could not open file for saving!\n");
        return;
    }

    struct Student* curr = head;
    while (curr != NULL) {
        fwrite(curr, sizeof(struct Student) - sizeof(struct Student*), 1, fp);
        curr = curr->next;
    }
    fclose(fp);
}

// 4. Register Student
void registerStudent() {
    struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
    printf("\nEnter Student ID: ");
    scanf("%d", &newNode->id);

    // Check duplicate ID
    struct Student* check = head;
    while (check != NULL) {
        if (check->id == newNode->id) {
            printf("[ERROR] Student ID %d already exists!\n", newNode->id);
            free(newNode);
            return;
        }
        check = check->next;
    }

    printf("Enter Student Name: ");
    scanf(" %[^\n]", newNode->name);
    printf("Enter Course Fees Amount: ");
    scanf("%f", &newNode->fees);

    newNode->feePaid = 0;
    strcpy(newNode->course, "Not Allotted");
    strcpy(newNode->result, "Pending");
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Student* curr = head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    printf("[SUCCESS] Student Registered Successfully!\n");
}

// 5. Pay Fees and Allot Course
void payFeesAndAllotCourse() {
    int id, cChoice;
    printf("\nEnter Student ID for Fee Payment: ");
    scanf("%d", &id);

    struct Student* curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            if (curr->feePaid == 1) {
                printf("[INFO] Fees already paid! Current Course: %s\n", curr->course);
                return;
            }
            printf("Student Name: %s | Payable Fees: %.2f\n", curr->name, curr->fees);
            printf("Confirm Fee Payment? (1 = Yes, 0 = No): ");
            int confirm;
            scanf("%d", &confirm);

            if (confirm == 1) {
                curr->feePaid = 1;
                printf("\nSelect Course to Allot:\n1. DS\n2. AI\n3. ML\n4. Web\nChoice: ");
                scanf("%d", &cChoice);

                switch (cChoice) {
                    case 1: strcpy(curr->course, "DS"); break;
                    case 2: strcpy(curr->course, "AI"); break;
                    case 3: strcpy(curr->course, "ML"); break;
                    case 4: strcpy(curr->course, "Web"); break;
                    default: strcpy(curr->course, "DS"); printf("Defaulted to DS.\n");
                }
                printf("[SUCCESS] Fees Paid & Course '%s' Allotted!\n", curr->course);
            } else {
                printf("[CANCELLED] Payment cancelled.\n");
            }
            return;
        }
        curr = curr->next;
    }
    printf("[ERROR] Student ID %d not found!\n", id);
}

// 6. Declare Result
void declareResult() {
    int id, rChoice;
    printf("\nEnter Student ID to Declare Result: ");
    scanf("%d", &id);

    struct Student* curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            if (curr->feePaid == 0) {
                printf("[ERROR] Cannot declare result! Student has not paid fees/enrolled in a course.\n");
                return;
            }
            printf("Select Grade for %s (%s):\n1. Excellent\n2. Good\n3. Fail\nChoice: ", curr->name, curr->course);
            scanf("%d", &rChoice);

            switch (rChoice) {
                case 1: strcpy(curr->result, "Excellent"); break;
                case 2: strcpy(curr->result, "Good"); break;
                case 3: strcpy(curr->result, "Fail"); break;
                default: printf("[INVALID] Invalid grade choice.\n"); return;
            }
            printf("[SUCCESS] Result '%s' updated for %s!\n", curr->result, curr->name);
            return;
        }
        curr = curr->next;
    }
    printf("[ERROR] Student ID %d not found!\n", id);
}

// 7. Display All Students
void displayAllStudents() {
    if (head == NULL) {
        printf("\n[INFO] No student records found.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------\n");
    printf("%-6s %-20s %-10s %-10s %-10s %-12s\n", "ID", "NAME", "FEES", "STATUS", "COURSE", "RESULT");
    printf("--------------------------------------------------------------------------\n");

    struct Student* curr = head;
    while (curr != NULL) {
        printf("%-6d %-20s %-10.2f %-10s %-10s %-12s\n",
               curr->id,
               curr->name,
               curr->fees,
               curr->feePaid ? "Paid" : "Unpaid",
               curr->course,
               curr->result);
        curr = curr->next;
    }
    printf("--------------------------------------------------------------------------\n");
}

// 8. Search Student
void searchStudent() {
    int id;
    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);

    struct Student* curr = head;
    while (curr != NULL) {
        if (curr->id == id) {
            printf("\n--- Student Record Found ---\n");
            printf("ID     : %d\n", curr->id);
            printf("Name   : %s\n", curr->name);
            printf("Fees   : %.2f (%s)\n", curr->fees, curr->feePaid ? "Paid" : "Unpaid");
            printf("Course : %s\n", curr->course);
            printf("Result : %s\n", curr->result);
            return;
        }
        curr = curr->next;
    }
    printf("[ERROR] Student ID %d not found!\n", id);
}

// Free dynamically allocated Linked List nodes
void freeMemory() {
    struct Student* curr = head;
    while (curr != NULL) {
        struct Student* temp = curr;
        curr = curr->next;
        free(temp);
    }
    head = NULL;
}
