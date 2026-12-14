#include <stdio.h>
#include <stdlib.h>

struct Emp {
    int id;
    char name[30], dept[20], date[15];
    float sal;
} e[100];

int n = 0;

int same(char *a, char *b) {
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

int main() {
    int ch = -1, id, i, j;
    char key[30];

    while (ch != 0) {
        printf("\n--- EMPLOYEE MANAGEMENT SYSTEM ---\n"
               "1.Add 2.Modify 3.Delete 4.Display & Salary Report\n"
               "5.Dept List 6.Linear Search 7.Binary Search 0.Exit\nChoice: ");

        // If invalid input is left in buffer, clear it instead of stopping the loop
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice! Enter a number (0-7).\n");
            continue;
        }

        if (ch == 1) { // Module 1: Add
            printf("Enter ID: ");            scanf("%d", &e[n].id);
            printf("Enter Name: ");          scanf(" %[^\n]", e[n].name);
            printf("Enter Dept: ");          scanf(" %[^\n]", e[n].dept);
            printf("Enter Salary: ");        scanf("%f", &e[n].sal);
            printf("Enter Join Date (DD-MM-YYYY): "); scanf(" %[^\n]", e[n].date);
            n++;
            printf("--> Employee Added! Press 4 to view.\n");
        }
        else if (ch == 2) { // Module 1: Modify
            printf("Enter ID to modify: "); scanf("%d", &id);
            for (i = 0; i < n && e[i].id != id; i++);
            if (i < n) {
                printf("Enter New Name: ");    scanf(" %[^\n]", e[i].name);
                printf("Enter New Dept: ");    scanf(" %[^\n]", e[i].dept);
                printf("Enter New Salary: ");  scanf("%f", &e[i].sal);
                printf("Enter New Join Date: "); scanf(" %[^\n]", e[i].date);
                printf("--> Modified!\n");
            } else printf("ID not found.\n");
        }
        else if (ch == 3) { // Module 1: Delete
            printf("Enter ID to delete: "); scanf("%d", &id);
            for (i = 0; i < n && e[i].id != id; i++);
            if (i < n) {
                for (j = i; j < n - 1; j++) e[j] = e[j + 1];
                n--;
                printf("--> Deleted\n");
            } else printf("ID not found.\n");
        }
        else if (ch == 4) { // Module 2: Display & Salary Report
            if (n == 0) { printf("No records found. Add an employee first!\n"); continue; }
            float total = 0;
            printf("\nID\tName\t\tDept\tSalary\t\tJoinDate\n");
            for (i = 0; i < n; i++) {
                printf("%d\t%s\t\t%s\t%.2f\t\t%s\n", e[i].id, e[i].name, e[i].dept,
                       e[i].sal, e[i].date);
                total += e[i].sal;
            }
            printf("Total Salary: %.2f | Average Salary: %.2f\n", total, total / n);
        }
        else if (ch == 5) { // Module 2: Department-wise Listing
            printf("Enter Department: "); scanf(" %[^\n]", key);
            for (i = 0; i < n; i++) {
                if (same(e[i].dept, key))
                    printf("%d\t%s\t\t%.2f\t%s\n", e[i].id, e[i].name, e[i].sal,
                           e[i].date);
            }
        }
        else if (ch == 6) { // Module 3: Linear Search
            printf("Enter Name or Dept to search: "); scanf(" %[^\n]", key);
            int found = 0;
            for (i = 0; i < n; i++) {
                if (same(e[i].name, key) || same(e[i].dept, key)) {
                    printf("Found at index %d -> ID:%d | Name:%s | Dept:%s | Sal:%.2f\n",
                           i, e[i].id, e[i].name, e[i].dept, e[i].sal);
                    found = 1;
                }
            }
            if (!found) printf("No matching employee.\n");
        }
        else if (ch == 7) { // Module 4: Sort by ID + Binary Search
            printf("Enter ID to search: "); scanf("%d", &id);
            for (i = 0; i < n - 1; i++)
                for (j = 0; j < n - i - 1; j++)
                    if (e[j].id > e[j + 1].id) {
                        struct Emp temp = e[j]; e[j] = e[j + 1]; e[j + 1] = temp;
                    }

            int linComp = 0;
            for (i = 0; i < n; i++) { linComp++; if (e[i].id == id) break; }

            int l = 0, r = n - 1, binComp = 0, idx = -1;
            while (l <= r) {
                binComp++;
                int m = (l + r) / 2;
                if (e[m].id == id) { idx = m; break; }
                if (e[m].id < id) l = m + 1;
                else r = m - 1;
            }

            if (idx != -1)
                printf("Found -> Name:%s | Dept:%s | Sal:%.2f\n", e[idx].name,
                       e[idx].dept, e[idx].sal);
            else
                printf("ID not found.\n");

            printf("Comparisons -> Linear Search: %d | Binary Search: %d\n",
                   linComp, binComp);
        }
    }
    return 0;
}