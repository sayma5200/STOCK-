
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#endif

#define PRODUCT_COUNT 4
#define ORDER_COUNT 4
#define LOW_STOCK 10

// Product Structure

struct Product {
    int id;
    char name[30];
    int quantity;
    float price;
};

// Transaction Structure

struct Transaction {
    int id;
    char customer[30];
    char product[30];
    int quantity;
    float amount;
};

// Product Data (4)

struct Product products[PRODUCT_COUNT] = {
    {101, "Keyboard", 5, 500},
    {102, "Mouse", 8, 300},
    {103, "Monitor", 20, 8000},
    {104, "Printer", 3, 5000}
};

// Transaction Data (4)

struct Transaction orders[ORDER_COUNT] = {
    {501, "Asma", "Keyboard", 2, 1000},
    {502, "Rahim", "Mouse", 3, 900},
    {503, "Karim", "Monitor", 1, 8000},
    {504, "Hasan", "Printer", 2, 10000}
};

// Clear Input

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Password Function

void getPassword(char pass[])
{
    int i = 0, ch, show = 0;

    while (1)
    {
#ifdef _WIN32
        ch = _getch();
#else
        ch = getchar();
#endif

        if (ch == 13 || ch == '\n')
            break;

        if (ch == 9)
        {
            show = !show;
            continue;
        }

        if (ch == 8 || ch == 127)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (ch >= 32 && ch <= 126 && i < 49)
        {
            pass[i] = (char)ch;

            if (show == 0)
                printf("*");
            else
                printf("%c", ch);

            i++;
        }
    }

    pass[i] = '\0';
    printf("\n");
}

// View Products

void manageProduct()
{
    int i;

    printf("\n--- Manage Product ---\n");
    printf("ID\tProduct\t\tQuantity\tPrice\n");

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        printf("%d\t%-15s\t%d\t\t%.2f\n",
            products[i].id,
            products[i].name,
            products[i].quantity,
            products[i].price);
    }
}

// Manage Stock

void manageStock()
{
    int i, id, quantity, found = 0;

    printf("\n--- Manage Stock ---\n");
    printf("ID\tProduct\t\tStock\n");

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        printf("%d\t%-15s\t%d\n",
            products[i].id,
            products[i].name,
            products[i].quantity);
    }

    printf("\nEnter Product ID to Update Stock: ");

    if (scanf("%d", &id) != 1)
    {
        clearInput();
        printf("Invalid Input!\n");
        return;
    }

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        if (products[i].id == id)
        {
            found = 1;

            printf("Enter New Quantity: ");

            if (scanf("%d", &quantity) != 1 || quantity < 0)
            {
                clearInput();
                printf("Invalid Quantity!\n");
                return;
            }

            products[i].quantity = quantity;

            printf("Stock Updated Successfully!\n");
            break;
        }
    }

    if (found == 0)
        printf("Product Not Found!\n");
}

// View Dashboard

void viewDashboard()
{
    int i, totalStock = 0;
    float totalSales = 0;

    for (i = 0; i < PRODUCT_COUNT; i++)
        totalStock += products[i].quantity;

    for (i = 0; i < ORDER_COUNT; i++)
        totalSales += orders[i].amount;

    printf("\n--- Manager Dashboard ---\n");

    printf("Total Products: %d\n", PRODUCT_COUNT);
    printf("Total Stock: %d\n", totalStock);
    printf("Total Orders: %d\n", ORDER_COUNT);
    printf("Total Sales: %.2f\n", totalSales);
}

// Low Stock Alerts

void lowStockAlerts()
{
    int i, found = 0;

    printf("\n--- Low Stock Alerts ---\n");

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        if (products[i].quantity <= LOW_STOCK)
        {
            printf("%s - Only %d pieces left!\n",
                products[i].name,
                products[i].quantity);

            found = 1;
        }
    }

    if (found == 0)
        printf("No Low Stock Alert!\n");
}

// Transaction History

void transactionHistory()
{
    int i;

    printf("\n--- Transaction History ---\n");

    printf("ID\tCustomer\tProduct\t\tQty\tAmount\n");

    for (i = 0; i < ORDER_COUNT; i++)
    {
        printf("%d\t%-12s\t%-12s\t%d\t%.2f\n",
            orders[i].id,
            orders[i].customer,
            orders[i].product,
            orders[i].quantity,
            orders[i].amount);
    }
}

// Search Product

void searchProduct()
{
    int id, i, found = 0;

    printf("\n--- Search Product ---\n");

    printf("Enter Product ID: ");

    if (scanf("%d", &id) != 1)
    {
        clearInput();
        printf("Invalid Input!\n");
        return;
    }

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        if (products[i].id == id)
        {
            printf("\nProduct Found!\n");

            printf("ID: %d\n", products[i].id);
            printf("Name: %s\n", products[i].name);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Price: %.2f\n", products[i].price);

            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Product Not Found!\n");
}

// Export Report

void exportReport()
{
    int i, totalStock = 0;
    float totalSales = 0;

    printf("\n--- Inventory Report ---\n");

    printf("ID\tProduct\t\tStock\tPrice\n");

    for (i = 0; i < PRODUCT_COUNT; i++)
    {
        printf("%d\t%-15s\t%d\t%.2f\n",
            products[i].id,
            products[i].name,
            products[i].quantity,
            products[i].price);

        totalStock += products[i].quantity;
    }

    for (i = 0; i < ORDER_COUNT; i++)
        totalSales += orders[i].amount;

    printf("\nTotal Products: %d\n", PRODUCT_COUNT);
    printf("Total Stock: %d\n", totalStock);
    printf("Total Orders: %d\n", ORDER_COUNT);
    printf("Total Sales: %.2f\n", totalSales);

    printf("\nReport Displayed Successfully!\n");
}

// Manager Menu

void managerMenu()
{
    int choice;

    do
    {
        printf("\n====== MANAGER MENU ======\n");

        printf("1. Manage Product\n");
        printf("2. Manage Stock\n");
        printf("3. View Dashboard\n");
        printf("4. Generate Low Stock Alerts\n");
        printf("5. View Transaction History\n");
        printf("6. Search Product\n");
        printf("7. Export Report\n");
        printf("8. Logout\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Invalid Choice!\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                manageProduct();
                break;

            case 2:
                manageStock();
                break;

            case 3:
                viewDashboard();
                break;

            case 4:
                lowStockAlerts();
                break;

            case 5:
                transactionHistory();
                break;

            case 6:
                searchProduct();
                break;

            case 7:
                exportReport();
                break;

            case 8:
                printf("\nLogged Out Successfully!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 8);
}

// Main Function

int main()
{
    char username[50], password[50];
    char u[50], p[50];

    printf("\n--- Manager Registration ---\n");

    printf("Username: ");
    scanf("%49s", username);
    clearInput();

    printf("Password (Press Tab to show): ");
    getPassword(password);

    printf("\nRegistration Successful!\n");

    // Manager Login

    printf("\n--- Manager Login ---\n");

    printf("Username: ");
    scanf("%49s", u);
    clearInput();

    printf("Password (Press Tab to show): ");
    getPassword(p);

    // Login Check

    if (strcmp(username, u) == 0 &&
        strcmp(password, p) == 0)
    {
        printf("\nLogin Successful!\n");

        managerMenu();
    }
    else
    {
        printf("\nLogin Failed!\n");
    }

    return 0;
}
