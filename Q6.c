#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FILENAME "members.dat"
typedef struct {
    int id;
    char name[100];
    char batch[20];
    char membership[10];
    char regDate[11];
    char dob[11];
    char interest[10];
} Student;
Student* loadDatabase(int *studentCount) {
    FILE *file = fopen(FILENAME, "rb");
    if (!file) {
        *studentCount = 0;
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    *studentCount = size / sizeof(Student);
    if (*studentCount == 0) {
        fclose(file);
        return NULL;
    }
    Student *students = malloc(sizeof(Student) * (*studentCount));
    if (!students) {
        perror("Memory allocation failed");
        fclose(file);
        exit(1);
    }
    fread(students, sizeof(Student), *studentCount, file);
    fclose(file);
    return students;
}
void saveDatabase(Student *students, int studentCount) {
    FILE *file = fopen(FILENAME, "wb");
    if (!file) {
        perror("Cannot open file to save");
        return;
    }
    fwrite(students, sizeof(Student), studentCount, file);
    fclose(file);
}
Student* addStudent(Student *students, int *studentCount, Student newStudent) {
    int i;
	for ( i = 0; i < *studentCount; i++) {
        if (students[i].id == newStudent.id) {
            printf("Student ID already exists!\n");
            return students;
        }
    }

    Student *temp = realloc(students, sizeof(Student) * (*studentCount + 1));
    if (!temp) {
        printf("Memory allocation failed\n");
        return students;
    }
    students = temp;
    students[*studentCount] = newStudent;
    (*studentCount)++;
    saveDatabase(students, *studentCount);
    printf("Student added successfully.\n");
    return students;
}

void updateStudent(Student *students, int studentCount, int studentID) {
    int i;
	for ( i = 0; i < studentCount; i++) {
        if (students[i].id == studentID) {
            printf("Enter new batch: ");
            getchar();
            fgets(students[i].batch, 20, stdin);
            students[i].batch[strcspn(students[i].batch, "\n")] = 0;

            printf("Enter new membership type (IEEE/ACM): ");
            fgets(students[i].membership, 10, stdin);
            students[i].membership[strcspn(students[i].membership, "\n")] = 0;

            saveDatabase(students, studentCount);
            printf("Student updated successfully.\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", studentID);
}
Student* deleteStudent(Student *students, int *studentCount, int studentID) {
    int found = 0,i,j;
    for ( i = 0; i < *studentCount; i++) {
        if (students[i].id == studentID) {
            found = 1;
            for ( j = i; j < *studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            (*studentCount)--;
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", studentID);
        return students;
    }
    Student *temp = realloc(students, sizeof(Student) * (*studentCount));
    if (!temp && *studentCount > 0) {
        printf("Memory allocation failed\n");
        return students;
    }
    students = temp;
    saveDatabase(students, *studentCount);
    printf("Student deleted successfully.\n");
    return students;
}

void printAllStudents(Student *students, int studentCount) {
    int i;
	if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }

    for ( i = 0; i < studentCount; i++) {
        printf("\nID: %d\nName: %s\nBatch: %s\nMembership: %s\nReg Date: %s\nDOB: %s\nInterest: %s\n",
               students[i].id, students[i].name, students[i].batch, students[i].membership,
               students[i].regDate, students[i].dob, students[i].interest);
    }
}

void printBatchReport(Student *students, int studentCount, char *batchName, char *interest) {
    int found = 0,i;
    for ( i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batchName) == 0 &&
            (strcmp(students[i].interest, interest) == 0 || strcmp(students[i].interest, "Both") == 0)) {
            printf("ID: %d, Name: %s, Membership: %s\n", students[i].id, students[i].name, students[i].membership);
            found = 1;
        }
    }
    if (!found) {
        printf("No students found for batch %s with interest %s.\n", batchName, interest);
    }
}
void getStringInput(char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    getchar();
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}
int main() {
    int studentCount = 0;
    Student *students = loadDatabase(&studentCount);

    int choice;
    while (1) {
        printf("\t\n===IEEE/ACM Membership Manager===\n");
        printf("1. Register a Student\n2. Update Student\n3. Delete Student\n4. View All Students\n5. Batch Report\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Student studentToAdd;
            printf("Enter ID: ");
            scanf("%d", &studentToAdd.id);
            getStringInput("Enter full name: ", studentToAdd.name, 100);
            getStringInput("Enter batch : ", studentToAdd.batch, 20);
            getStringInput("Enter membership type (IEEE/ACM): ", studentToAdd.membership, 10);
            getStringInput("Enter registration date (YYYY-MM-DD): ", studentToAdd.regDate, 11);
            getStringInput("Enter date of birth (YYYY-MM-DD): ", studentToAdd.dob, 11);
            getStringInput("Enter interest (IEEE/ACM/Both): ", studentToAdd.interest, 10);

            students = addStudent(students, &studentCount, studentToAdd);
        }
        else if (choice == 2) {
            int studentID;
            printf("Enter student ID to update: ");
            scanf("%d", &studentID);
            updateStudent(students, studentCount, studentID);
        }
        else if (choice == 3) {
            int studentID;
            printf("Enter student ID to delete: ");
            scanf("%d", &studentID);
            students = deleteStudent(students, &studentCount, studentID);
        }
        else if (choice == 4) {
            printAllStudents(students, studentCount);
        }
        else if (choice == 5) {
            char selectedBatch[20], selectedInterest[10];
            getStringInput("Enter batch: ", selectedBatch, 20);
            getStringInput("Enter interest: ", selectedInterest, 10);
            printBatchReport(students, studentCount, selectedBatch, selectedInterest);
        }
        else if (choice == 6) {
            free(students);
            break;
        }
        else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
