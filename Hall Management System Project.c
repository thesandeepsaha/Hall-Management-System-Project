#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Student
{
    int id;
    char name[50];
    char room[10];
    int isNew;
    struct Student *next;
};
struct Account
{
    int id;
    char name[50];
    int totalFees;
    int paidFees;
    int due;
    struct Account *next;
};
struct Student *head = NULL;
struct Account *accHead = NULL;
void setColor(char c1, char c2)
{
    char cmd[10];
    sprintf(cmd, "color %c%c", c1, c2);
    system(cmd);
}
void titleScreen()
{
    printf("\n==============================\n");
    printf(" HALL MANAGEMENT SYSTEM\n");
    printf(" PROJECT\n");
    printf("==============================\n");
    printf("Developed By:\n");
    printf("1. Sandeep Saha(251-15-075)\n");
    printf("2. Ahonaf Jakir(251-15-647)\n");
    printf("3. Sajidur Rahman(251-15-795)\n");
    printf("4. Hridoy Islam(251-15-072)\n");
    printf("==============================\n");
}
int adminLogin()
{
    char u[20], p[20];
    int choice;
    printf("\n--- Admin Login Menu ---\n1. Login\n2. Exit\nEnter your choice: ");
    scanf("%d", &choice);
    if (choice == 1)
    {
        printf("\nUsername: ");
        scanf("%s", u);
        printf("Password: ");
        scanf("%s", p);
        if (strcmp(u, "Aspire") == 0 && strcmp(p, "12345") == 0)
        {
            printf("\nLogin Successful!\n");
            return 1;
        }
        else
        {
            printf("\nInvalid Login!\n");
            return 0;
        }
    }
    return 0;
}
void menu()
{
    printf("\n===== Hall Management System =====\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Delete Student\n");
    printf("5. Add Account\n");
    printf("6. Display Accounts\n");
    printf("7. Sort Students (By ID)\n");
    printf("8. Exit\n");
    printf("Choose Option: ");
}
struct Student* linearSearch(int sid)
{
    struct Student *t = head;
    while (t)
    {
        if (t->id == sid)
            return t;
        t = t->next;
    }
    return NULL;
}
void bubbleSortStudents()
{
    if (!head) return;
    struct Student *i, *j;
    int tempId;
    char tempName[50], tempRoom[10];
    int tempNew;
    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->id > j->id)
            {
                tempId = i->id;
                i->id = j->id;
                j->id = tempId;
                strcpy(tempName, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, tempName);
                strcpy(tempRoom, i->room);
                strcpy(i->room, j->room);
                strcpy(j->room, tempRoom);
                tempNew = i->isNew;
                i->isNew = j->isNew;
                j->isNew = tempNew;
            }
        }
    }
    printf("\nStudents Sorted by ID!\n");
}
void loadStudents()
{
    FILE *fp = fopen("students.dat", "r");
    if (!fp)
        return;
    while (1)
    {
        struct Student *n = (struct Student *)malloc(sizeof(struct Student));
        if (fscanf(fp, "%d %s %s", &n->id, n->name, n->room) != 3)
        {
            free(n);
            break;
        }
        n->isNew = 0;
        n->next = head;
        head = n;
    }
    fclose(fp);
}
void saveStudents()
{
    FILE *fp = fopen("students.dat", "w");
    struct Student *t = head;
    while (t)
    {
        fprintf(fp, "%d %s %s\n", t->id, t->name, t->room);
        t = t->next;
    }
    fclose(fp);
}
void addStudent()
{
    struct Student *n = (struct Student *)malloc(sizeof(struct Student));
    printf("\nEnter ID: ");
    scanf("%d", &n->id);
    printf("Enter Name: ");
    scanf("%s", n->name);
    printf("Enter Room: ");
    scanf("%s", n->room);
    n->isNew = 1;
    n->next = head;
    head = n;
    saveStudents();
    printf("\nStudent Added!\n");
}
void displayStudents()
{
    struct Student *t = head;
    int found = 0;
    printf("\n--- Students List ---\n");
    while (t)
    {
        printf("ID: %d | Name: %s | Room: %s\n", t->id, t->name, t->room);
        found = 1;
        t = t->next;
    }
    if (!found)
        printf("No students found!\n");
}
void searchStudent()
{
    int sid;
    printf("\nEnter ID to Search: ");
    scanf("%d", &sid);
    struct Student *res = linearSearch(sid);
    if (res)
        printf("\nFound! ID: %d | Name: %s | Room: %s\n",
               res->id, res->name, res->room);
    else
        printf("\nNot Found!\n");
}
void deleteStudent()
{
    int sid;
    printf("\nEnter ID to Delete: ");
    scanf("%d", &sid);
    struct Student *t = head, *prev = NULL;
    while (t)
    {
        if (t->id == sid)
        {
            if (prev == NULL)
                head = t->next;
            else
                prev->next = t->next;
            free(t);
            saveStudents();
            printf("\nDeleted Successfully!\n");
            return;
        }
        prev = t;
        t = t->next;
    }
    printf("\nStudent Not Found!\n");
}
void addAccount()
{
    struct Account *n = (struct Account *)malloc(sizeof(struct Account));
    printf("\nEnter Student ID: ");
    scanf("%d", &n->id);
    printf("Enter Student Name: ");
    scanf("%s", n->name);
    printf("Enter Total Fees: ");
    scanf("%d", &n->totalFees);
    printf("Enter Paid Fees: ");
    scanf("%d", &n->paidFees);
    n->due = n->totalFees - n->paidFees;
    n->next = accHead;
    accHead = n;
    printf("\nAccount Added Successfully!\n");
}
void displayAccounts()
{
    struct Account *t = accHead;
    if (!t)
    {
        printf("\nNo Accounts Found!\n");
        return;
    }
    printf("\n--- Accounts List ---\n");
    while (t)
    {
        printf("ID: %d | Name: %s | Total: %d | Paid: %d | Due: %d\n",
               t->id, t->name, t->totalFees, t->paidFees, t->due);
        t = t->next;
    }
}
int main()
{
    setColor('0', '7');
    titleScreen();
    if (!adminLogin())
    {
        printf("\nExiting System...\n");
        return 0;
    }
    loadStudents();
    int choice;
    while (1)
    {
        menu();
        scanf("%d", &choice);
        switch (choice)
        {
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
            deleteStudent();
            break;
        case 5:
            addAccount();
            break;
        case 6:
            displayAccounts();
            break;
        case 7:
            bubbleSortStudents();
            break;
        case 8:
            printf("\nExiting...\n");
            saveStudents();
            return 0;
        default:
            printf("\nInvalid Option!\n");
        }
    }
    return 0;
}
