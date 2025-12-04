#include <stdio.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    char desig[50];
    float salary;
};

void display(struct Employee emp[], int n)
{
    printf("\n================== Employee Records ==================\n\n");

    for (int i = 0; i < n; i++)
    {
        printf("Employee %d:\n", i + 1);
        printf("ID: %d\n", emp[i].id);
        printf("Name: %s\n", emp[i].name);
        printf("Designation: %s\n", emp[i].desig);
        printf("Salary: %.2f\n", emp[i].salary);
        printf("=====================================================\n");
    }
}

void maxSal(struct Employee emp[], int n)
{
    int maxIndex = 0;

    for (int i = 1; i < n; i++)
    {
        if (emp[i].salary > emp[maxIndex].salary)
        {
            maxIndex = i;
        }
    }

    printf("\nEmployee With Highest Salary:\n");
    printf("ID: %d\n", emp[maxIndex].id);
    printf("Name: %s\n", emp[maxIndex].name);
    printf("Designation: %s\n", emp[maxIndex].desig);
    printf("Salary: %.2f\n", emp[maxIndex].salary);
}

void search(struct Employee emp[], int n)
{
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        int id;
        printf("Enter ID to search: ");
        scanf("%d", &id);

        for (int i = 0; i < n; i++)
        {
            if (emp[i].id == id)
            {
                printf("\nRecord Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].desig);
                printf("Salary: %.2f\n", emp[i].salary);
                return;
            }
        }

        printf("\nNo employee found with this ID.\n");
    }

    else if (choice == 2)
    {
        char name[50];
        printf("Enter Name to search: ");
        scanf("%s", name);

        for (int i = 0; i < n; i++)
        {
            if (strcmp(emp[i].name, name) == 0)
            {
                printf("\nRecord Found:\n");
                printf("ID: %d\n", emp[i].id);
                printf("Name: %s\n", emp[i].name);
                printf("Designation: %s\n", emp[i].desig);
                printf("Salary: %.2f\n", emp[i].salary);
                return;
            }
        }

        printf("\nNo employee found with this name.\n");
    }

    else
    {
        printf("Invalid choice.\n");
    }
}

int main()
{
    int n;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee emp[n];

    for (int i = 0; i < n; i++)
    {
        printf("\nEmployee %d:\n", i + 1);

        printf("Enter ID: ");
        scanf("%d", &emp[i].id);

        printf("Enter Name: ");
        scanf("%s", emp[i].name);

        printf("Enter Designation: ");
        scanf("%s", emp[i].desig);

        printf("Enter Salary: ");
        scanf("%f", &emp[i].salary);
    }

    display(emp, n);

    maxSal(emp, n);

    search(emp, n);

    return 0;
}
