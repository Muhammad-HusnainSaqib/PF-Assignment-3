#include <stdio.h>
#include <string.h>
struct ERecord{
    int Id;
    char name[20];
    char Designation[30];
    int salary;
};

void displayEmployees(struct ERecord emp[5]){
    int i;
    printf("\n%-10s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("-------------------------------------------------------------------\n");

    for(i = 0; i < 5; i++){
        printf("%-10d %-20s %-20s %-10d\n",
               emp[i].Id,
               emp[i].name,
               emp[i].Designation,
               emp[i].salary);
    }
}
void searchEmployee(struct ERecord emp[5]) {
    int choice;
    printf("\n## Search Employee ##\n");
    printf("Search by:\n1. ID\n2. Name\nEnter choice (1 or 2): ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice.\n");
        while (getchar() != '\n'); // Clear input buffer
        return;
    }
    while (getchar() != '\n'); 

    int found = 0;

    if (choice == 1) {
        int searchId, i;
        printf("Enter the ID to search: ");
        scanf("%d", &searchId);
        
        for (i = 0; i < 5; i++) {
            if (emp[i].Id == searchId) {
                printf("Employee found (ID: %d, Name: %s).\n", emp[i].Id, emp[i].name);
                found = 1;
                break; 
            }
        }
    } else if (choice == 2) {
        char searchName[20];
        int i;
        printf("Enter the Name to search: ");
        fgets(searchName, sizeof(searchName), stdin);
        searchName[strcspn(searchName, "\n")] = '\0'; // Remove newline

        for (i = 0; i < 5; i++) {
                if (strcmp(emp[i].name, searchName) == 0) { 
                printf("Employee found (ID: %d, Name: %s).\n", emp[i].Id, emp[i].name);
                found = 1;
                printf("Name Found at %d" , i + 1);
            }
        }
    }

    if (!found) {
        printf("Employee not found.\n");
    }
}
void salaryInc(struct ERecord emp[5]){
    int i;
    for(i = 0; i < 5; i++){
        if(emp[i].salary < 50000){
            emp[i].salary *= 1.10;
        } 
    }
}
int main(){
    struct ERecord Employees[5];
    int i;
    for(i = 0; i < 5;i++){
        printf("Enter employee details:\n");

        printf("ID: ");
        scanf("%d", &Employees[i].Id);
        getchar(); // clear newline

        printf("Name: ");
        fgets(Employees[i].name, sizeof(Employees[i].name), stdin);
        Employees[i].name[strcspn(Employees[i].name, "\n")] = '\0';

        printf("Designation: ");
        fgets(Employees[i].Designation, sizeof(Employees[i].Designation), stdin);
        Employees[i].Designation[strcspn(Employees[i].Designation, "\n")] = '\0';

        printf("Salary: ");
        scanf("%d", &Employees[i].salary);
        getchar();

    }
    displayEmployees(Employees);
    searchEmployee(Employees);
    salaryInc(Employees);
    displayEmployees(Employees);
    return 0;
}
