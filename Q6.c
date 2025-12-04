#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int studentID;
    char fullName[100];
    char batch[50];
    char membershipType[10];
    char registrationDate[12];
    char dob[12];
    char interest[10];
};

struct Student *students = NULL;
int studentCount = 0;
int capacity = 0;

void ensureCapacity() {
    if (studentCount >= capacity) {
        capacity = (capacity == 0) ? 10 : capacity * 2;
        students = realloc(students, capacity * sizeof(struct Student));
    }
}

int isUniqueID(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == id)
            return 0;
    }
    return 1;
}

struct Student inputStudent() {
    struct Student s;

    do {
        printf("Enter Student ID: ");
        scanf("%d", &s.studentID);
    } while (!isUniqueID(s.studentID));

    printf("Enter Full Name: ");
    getchar();
    fgets(s.fullName, 100, stdin);
    s.fullName[strcspn(s.fullName, "\n")] = 0;

    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    fgets(s.batch, 50, stdin);
    s.batch[strcspn(s.batch, "\n")] = 0;

    printf("Enter Membership Type (IEEE/ACM): ");
    fgets(s.membershipType, 10, stdin);
    s.membershipType[strcspn(s.membershipType, "\n")] = 0;

    printf("Enter Registration Date (YYYY-MM-DD): ");
    fgets(s.registrationDate, 12, stdin);
    s.registrationDate[strcspn(s.registrationDate, "\n")] = 0;

    printf("Enter Date of Birth (YYYY-MM-DD): ");
    fgets(s.dob, 12, stdin);
    s.dob[strcspn(s.dob, "\n")] = 0;

    printf("Interest (IEEE/ACM/Both): ");
    fgets(s.interest, 10, stdin);
    s.interest[strcspn(s.interest, "\n")] = 0;

    return s;
}

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;

    struct Student temp;
    while (fread(&temp, sizeof(struct Student), 1, fp)) {
        ensureCapacity();
        students[studentCount++] = temp;
    }
    fclose(fp);
}

void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) return;
    fwrite(students, sizeof(struct Student), studentCount, fp);
    fclose(fp);
}

void addStudent(const char *filename) {
    ensureCapacity();
    students[studentCount++] = inputStudent();
    saveDatabase(filename);
    printf("Student added successfully!\n");
}

void updateStudent(int studentID, const char *filename) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            printf("Enter new Batch: ");
            getchar();
            fgets(students[i].batch, 50, stdin);
            students[i].batch[strcspn(students[i].batch, "\n")] = 0;

            printf("Enter new Membership Type: ");
            fgets(students[i].membershipType, 10, stdin);
            students[i].membershipType[strcspn(students[i].membershipType, "\n")] = 0;

            saveDatabase(filename);
            printf("Record updated!\n");
            return;
        }
    }
    printf("Student ID not found!\n");
}

void deleteStudent(int studentID, const char *filename) {
    int index = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == studentID) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Student not found!\n");
        return;
    }

    for (int i = index; i < studentCount - 1; i++)
        students[i] = students[i + 1];

    studentCount--;
    saveDatabase(filename);
    printf("Record deleted successfully!\n");
}

void displayAllStudents() {
    for (int i = 0; i < studentCount; i++) {
        printf("ID: %d | Name: %s | Batch: %s | Membership: %s | Interest: %s\n", 
               students[i].studentID, students[i].fullName, students[i].batch, 
               students[i].membershipType, students[i].interest);
    }
}

void generateBatchReport() {
    char batch[50];
    char membership[10];

    printf("Enter Batch to filter: ");
    getchar();
    fgets(batch, 50, stdin);
    batch[strcspn(batch, "\n")] = 0;

    printf("Enter Membership Filter (IEEE/ACM/Both): ");
    fgets(membership, 10, stdin);
    membership[strcspn(membership, "\n")] = 0;

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batch) == 0 && strcmp(students[i].interest, membership) == 0) {
            printf("ID: %d | Name: %s | Membership: %s\n", 
                   students[i].studentID, students[i].fullName, students[i].membershipType);
        }
    }
}

int main() {
    const char *filename = "members.dat";
    loadDatabase(filename);

    int choice, id;

    while (1) {
        printf("1. Register New Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Batch-wise Report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent(filename);
                break;
            case 2:
                printf("Enter Student ID to update: ");
                scanf("%d", &id);
                updateStudent(id, filename);
                break;
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id, filename);
                break;
            case 4:
                displayAllStudents();
                break;
            case 5:
                generateBatchReport();
                break;
            case 6:
                saveDatabase(filename);
                free(students);
                return 0;
        }
    }
}