
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

#define MAX 50

struct Employee {
    int id;
    char name[50];
    char username[30];
    unsigned long passwordHash;
};

struct Employee staff[MAX];
int staffCount = 0;

void readLine(char s[], int size) {
    fgets(s, size, stdin);
    s[strcspn(s, "\n")] = '\0';
}

int readNumber() {
    char s[30];
    readLine(s, 30);
    return atoi(s);
}

unsigned long hashPassword(char pass[]) {
    unsigned long hash = 5381;
    int i;

    for (i = 0; pass[i] != '\0'; i++)
        hash = hash * 33 + pass[i];

    return hash;
}

void getPassword(char pass[], int show) {
    int i = 0;
    int ch;

    while (1) {
        ch = _getch();

        if (ch == 13)
            break;

        if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        }
        else if (ch >= 32 && ch <= 126 && i < 49) {
            pass[i] = ch;
            i++;

            if (show == 1)
                printf("%c", ch);
            else
                printf("*");

            fflush(stdout);
        }
    }

    pass[i] = '\0';
    printf("\n");
}

int usernameExists(char username[]) {
    int i;

    for (i = 0; i < staffCount; i++) {
        if (strcmp(staff[i].username, username) == 0)
            return 1;
    }

    return 0;
}

void registration() {
    char pass[50];
    int show;

    if (staffCount >= MAX) {
        printf("Registration Full!\n");
        return;
    }

    printf("\n--- Sales Staff Registration ---\n");

    staff[staffCount].id = 401 + staffCount;

    printf("Enter Name: ");
    readLine(staff[staffCount].name, 50);

    printf("Enter Username: ");
    readLine(staff[staffCount].username, 30);

    if (strlen(staff[staffCount].username) == 0 ||
        usernameExists(staff[staffCount].username)) {
        printf("Invalid or Existing Username!\n");
        return;
    }

    printf("Password Show (1) or Hide (2): ");
    show = readNumber();

    if (show != 1 && show != 2) {
        printf("Invalid Choice!\n");
        return;
    }

    printf("Enter Password: ");
    getPassword(pass, show);

    if (strlen(pass) == 0) {
        printf("Empty Password!\n");
        return;
    }

    staff[staffCount].passwordHash = hashPassword(pass);

    printf("Registration Successful!\n");
    printf("Employee ID: %d\n", staff[staffCount].id);

    staffCount++;
}

int login() {
    char username[30];
    char pass[50];
    int show, i;

    printf("\n--- Sales Staff Login ---\n");

    printf("Enter Username: ");
    readLine(username, 30);

    printf("Password Show (1) or Hide (2): ");
    show = readNumber();

    if (show != 1 && show != 2) {
        printf("Invalid Choice!\n");
        return -1;
    }

    printf("Enter Password: ");
    getPassword(pass, show);

    for (i = 0; i < staffCount; i++) {
        if (strcmp(username, staff[i].username) == 0 &&
            hashPassword(pass) == staff[i].passwordHash) {

            printf("Login Successful!\n");
            return i;
        }
    }

    printf("Wrong Username or Password!\n");
    return -1;
}

void viewProducts() {
    printf("\n--- Product List ---\n");
    printf("ID    Product       Quantity    Price\n");
    printf("101   Keyboard      20          800 Taka\n");
    printf("102   Mouse         15          400 Taka\n");
    printf("103   Monitor       10          8500 Taka\n");
}

void customerInfo() {
    printf("\n--- Customer Information ---\n");
    printf("1. Asma   - 01711111111\n");
    printf("2. Rahim  - 01822222222\n");
}

void salesReport() {
    printf("\n--- Sales Report ---\n");
    printf("Total Orders: 10\n");
    printf("Total Sales: 15000 Taka\n");
}

void dashboard(int index) {
    int choice;

    do {
        printf("\n===== Sales Staff Dashboard =====\n");
        printf("Welcome, %s!\n", staff[index].name);

        printf("1. My Information\n");
        printf("2. View Products\n");
        printf("3. Customer Information\n");
        printf("4. Sales Report\n");
        printf("5. Logout\n");

        printf("Enter Choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                printf("\nEmployee ID: %d\n", staff[index].id);
                printf("Name: %s\n", staff[index].name);
                printf("Username: %s\n", staff[index].username);
                printf("Role: Sales Staff\n");
                break;

            case 2:
                viewProducts();
                break;

            case 3:
                customerInfo();
                break;

            case 4:
                salesReport();
                break;

            case 5:
                printf("Logged Out Successfully!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 5);
}

int main() {
    int choice, index;

    do {
        printf("\n===== Sales Staff System =====\n");
        printf("1. Registration\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        choice = readNumber();

        switch (choice) {
            case 1:
                registration();
                break;

            case 2:
                index = login();

                if (index != -1)
                    dashboard(index);
                break;

            case 3:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 3);

    return 0;
}
