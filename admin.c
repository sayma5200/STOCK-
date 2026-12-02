#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#endif

#define CUSTOMER_COUNT 2
#define SUPPLIER_COUNT 2
#define MANAGER_COUNT 2
#define SALES_COUNT 2
#define PRODUCT_COUNT 3
#define ORDER_COUNT 2

// Structures

struct Customer {
    int id;
    char name[30];
    char phone[20];
};

struct Supplier {
    int id;
    char name[30];
    char product[30];
};

struct StoreManager {
    int id;
    char name[30];
    char phone[20];
};

struct SalesStaff {
    int id;
    char name[30];
    char phone[20];
};

struct Product {
    int id, quantity;
    char name[30];
    float price;
};

struct Order {
    int id;
    char customer[30];
    float amount;
};

// Sample Data

struct Customer customers[CUSTOMER_COUNT] = {
    {101, "SAYMA", "01711111111"},
    {102, "RAJ", "01822222222"},
    {103, "FARHAN","01407348661"}
};

struct Supplier suppliers[SUPPLIER_COUNT] = {
    {201, "KABIR", "Keyboard"},
    {202, "SADIK", "Mouse"},
    {203, "JAHED", "Printer"}
};

struct StoreManager managers[MANAGER_COUNT] = {
    {301, "Sakib", "01911111111"},
    {302, "Rafi", "01522222222"},
     {303, "Nuhas", "01722222222"}
};

struct SalesStaff salesStaff[SALES_COUNT] = {
    {401, "Nayeem", "01711111111"},
    {402, "Kamal", "01622222222"},
    {403, "Anis", "01922222222"}

};

struct Product products[PRODUCT_COUNT] = {
    {1, "Keyboard", 20, 500},
    {2, "Mouse", 30, 300},
    {3, "Monitor", 10, 8000}
};

struct Order orders[ORDER_COUNT] = {
    {501, "Asma", 1000},
    {502, "Rahim", 800},
    {503, "Fahim", 100}
};

// Input Function

void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char text[], int size) {
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

// Password Function

void readPassword(char password[], int size, int show) {
    int i = 0;
    int ch;

    printf("Password: ");

#ifdef _WIN32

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
        else if (ch >= 32 && ch <= 126 && i < size - 1) {
            password[i++] = (char)ch;

            if (show == 1)
                printf("%c", ch);
            else
                printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");

#else

    readLine(password, size);

#endif
}

// Admin Login

void login() {
    char username[30];
    char password[30];
    int show;

    while (1) {
        printf("\n====== ADMIN LOGIN ======\n");

        printf("Username: ");
        readLine(username, sizeof(username));

        printf("Show Password? (1=Yes, 0=No): ");

        if (scanf("%d", &show) != 1) {
            clearInput();
            printf("Invalid Choice!\n");
            continue;
        }

        clearInput();

        if (show != 0 && show != 1) {
            printf("Invalid Choice! Try Again.\n");
            continue;
        }

        readPassword(password, sizeof(password), show);

        if (strcmp(username, "admin") == 0 &&
            strcmp(password, "Asma@123") == 0) {

            printf("\nLogin Successful!\n");
            break;
        }

        printf("\nInvalid Username or Password!\n");
        printf("Please Try Again.\n");
    }
}

// Create CSV Files

void createCSVFiles() {
    FILE *fp;
    int i;

    // Customer CSV

    fp = fopen("customers.csv", "w");

    if (fp != NULL) {
        fprintf(fp, "ID,Name,Phone\n");

        for (i = 0; i < CUSTOMER_COUNT; i++) {
            fprintf(fp, "%d,%s,%s\n",
                customers[i].id,
                customers[i].name,
                customers[i].phone);
        }

        fclose(fp);
        printf("customers.csv created successfully!\n");
    }
    else {
        printf("Customer CSV creation failed!\n");
    }

    // Store Manager CSV

    fp = fopen("store_managers.csv", "w");

    if (fp != NULL) {
        fprintf(fp, "ID,Name,Phone\n");

        for (i = 0; i < MANAGER_COUNT; i++) {
            fprintf(fp, "%d,%s,%s\n",
                managers[i].id,
                managers[i].name,
                managers[i].phone);
        }

        fclose(fp);
        printf("store_managers.csv created successfully!\n");
    }
    else {
        printf("Store Manager CSV creation failed!\n");
    }

    // Sales Staff CSV

    fp = fopen("sales_staff.csv", "w");

    if (fp != NULL) {
        fprintf(fp, "ID,Name,Phone\n");

        for (i = 0; i < SALES_COUNT; i++) {
            fprintf(fp, "%d,%s,%s\n",
                salesStaff[i].id,
                salesStaff[i].name,
                salesStaff[i].phone);
        }

        fclose(fp);
        printf("sales_staff.csv created successfully!\n");
    }
    else {
        printf("Sales Staff CSV creation failed!\n");
    }

    // Supplier CSV

    fp = fopen("suppliers.csv", "w");

    if (fp != NULL) {
        fprintf(fp, "ID,Name,Product\n");

        for (i = 0; i < SUPPLIER_COUNT; i++) {
            fprintf(fp, "%d,%s,%s\n",
                suppliers[i].id,
                suppliers[i].name,
                suppliers[i].product);
        }

        fclose(fp);
        printf("suppliers.csv created successfully!\n");
    }
    else {
        printf("Supplier CSV creation failed!\n");
    }
}

// View Customers

void viewCustomers() {
    int i;

    printf("\n--- Customer Information ---\n");
    printf("ID\tName\tPhone\n");

    for (i = 0; i < CUSTOMER_COUNT; i++) {
        printf("%d\t%s\t%s\n",
            customers[i].id,
            customers[i].name,
            customers[i].phone);
    }
}

// View Suppliers

void viewSuppliers() {
    int i;

    printf("\n--- Supplier Information ---\n");
    printf("ID\tName\tProduct\n");

    for (i = 0; i < SUPPLIER_COUNT; i++) {
        printf("%d\t%s\t%s\n",
            suppliers[i].id,
            suppliers[i].name,
            suppliers[i].product);
    }
}

// View Store Managers

void viewManagers() {
    int i;

    printf("\n--- Store Manager Information ---\n");
    printf("ID\tName\tPhone\n");

    for (i = 0; i < MANAGER_COUNT; i++) {
        printf("%d\t%s\t%s\n",
            managers[i].id,
            managers[i].name,
            managers[i].phone);
    }
}

// View Sales Staff

void viewSalesStaff() {
    int i;

    printf("\n--- Sales Staff Information ---\n");
    printf("ID\tName\tPhone\n");

    for (i = 0; i < SALES_COUNT; i++) {
        printf("%d\t%s\t%s\n",
            salesStaff[i].id,
            salesStaff[i].name,
            salesStaff[i].phone);
    }
}

// View Products

void viewProducts() {
    int i;

    printf("\n--- Product Information ---\n");
    printf("ID\tProduct\t\tQuantity\tPrice\n");

    for (i = 0; i < PRODUCT_COUNT; i++) {
        printf("%d\t%-15s\t%d\t\t%.2f\n",
            products[i].id,
            products[i].name,
            products[i].quantity,
            products[i].price);
    }
}

// View Stock

void viewStock() {
    int i;

    printf("\n--- Stock Information ---\n");

    for (i = 0; i < PRODUCT_COUNT; i++) {
        printf("%s: %d pieces\n",
            products[i].name,
            products[i].quantity);
    }
}

// View Orders

void viewOrders() {
    int i;

    printf("\n--- Sales and Orders ---\n");
    printf("Order ID\tCustomer\tAmount\n");

    for (i = 0; i < ORDER_COUNT; i++) {
        printf("%d\t\t%s\t\t%.2f\n",
            orders[i].id,
            orders[i].customer,
            orders[i].amount);
    }
}

// Inventory Report

void inventoryReport() {
    int i;
    int totalStock = 0;
    float totalSales = 0;

    for (i = 0; i < PRODUCT_COUNT; i++) {
        totalStock += products[i].quantity;
    }

    for (i = 0; i < ORDER_COUNT; i++) {
        totalSales += orders[i].amount;
    }

    printf("\n--- Inventory Report ---\n");

    printf("Total Products: %d\n", PRODUCT_COUNT);
    printf("Total Stock: %d\n", totalStock);
    printf("Total Orders: %d\n", ORDER_COUNT);
    printf("Total Sales: %.2f\n", totalSales);
    printf("Inventory Status: Available\n");
}

// View All Information

void viewAllInformation() {
    viewCustomers();
    viewSuppliers();
    viewManagers();
    viewSalesStaff();
    viewProducts();
    viewStock();
    viewOrders();
    inventoryReport();
}

// Admin Dashboard

void adminMenu() {
    int choice;

    do {
        printf("\n====== ADMIN DASHBOARD ======\n");

        printf("1. View Customers\n");
        printf("2. View Suppliers\n");
        printf("3. View Store Managers\n");
        printf("4. View Sales Staff\n");
        printf("5. View All Products\n");
        printf("6. View Stock Information\n");
        printf("7. View Sales and Orders\n");
        printf("8. Inventory Report\n");
        printf("9. View All Information\n");
        printf("10. Logout\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid Input! Enter a Number.\n");
            continue;
        }

        clearInput();

        switch (choice) {

            case 1:
                viewCustomers();
                break;

            case 2:
                viewSuppliers();
                break;

            case 3:
                viewManagers();
                break;

            case 4:
                viewSalesStaff();
                break;

            case 5:
                viewProducts();
                break;

            case 6:
                viewStock();
                break;

            case 7:
                viewOrders();
                break;

            case 8:
                inventoryReport();
                break;

            case 9:
                viewAllInformation();
                break;

            case 10:
                printf("\nAdmin Logged Out Successfully!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 10);
}

// Main Function

int main() {

    login();

    printf("\n--- Creating CSV Files ---\n");

    createCSVFiles();

    printf("\nAll Required CSV Files Have Been Saved!\n");

    adminMenu();

    return 0;
}