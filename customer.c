
#include <stdio.h>
#include <string.h>
#include <conio.h>

struct Product {
    int id, quantity;
    char name[50];
    float price;
};

void getPassword(char pass[], int show)
{
    int i = 0, ch;
    printf("Password: ");

    while(1)
    {
        ch = getch();

        if(ch == 13) break;

        if(ch == 8 && i > 0)
        {
            i--;
            printf("\b \b");
        }
        else if(ch >= 32 && ch <= 126 && i < 49)
        {
            pass[i++] = ch;
            printf(show ? "%c" : "*", ch);
        }
    }

    pass[i] = '\0';
    printf("\n");
}

void dashboard(char username[])
{
    struct Product p[3] = {
        {101, 20, "Keyboard", 800},
        {102, 15, "Mouse", 400},
        {103, 10, "Monitor", 8500}
    };

    int choice, i;

    do
    {
        printf("\n===== CUSTOMER DASHBOARD =====\n");
        printf("Welcome, %s!\n", username);

        printf("1. Customer Information\n");
        printf("2. View Products\n");
        printf("3. Order Now\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            printf("\n--- Customer Information ---\n");
            printf("Username: %s\n", username);
        }

        else if(choice == 2)
        {
            printf("\n--- Available Products ---\n");
            printf("ID\tName\t\tQuantity\tPrice\n");

            for(i = 0; i < 3; i++)
            {
                printf("%d\t%-12s\t%d\t\t%.2f\n",
                p[i].id, p[i].name,
                p[i].quantity, p[i].price);
            }
        }

        else if(choice == 3)
        {
            int id, found = 0;

            printf("Enter Product ID: ");
            scanf("%d", &id);

            for(i = 0; i < 3; i++)
            {
                if(p[i].id == id && p[i].quantity > 0)
                {
                    printf("Product: %s\n", p[i].name);
                    printf("Price: %.2f\n", p[i].price);
                    printf("Order selected successfully!\n");
                    found = 1;
                    break;
                }
            }

            if(found == 0)
                printf("Product not found or out of stock!\n");
        }

        else if(choice == 4)
            printf("Logged out!\n");

        else
            printf("Invalid choice!\n");

    } while(choice != 4);
}

int main()
{
    char username[50], password[50];
    char u[50], pass[50], name[50];

    int i, upper, lower, special, show, found;
    unsigned long h, saved;
    FILE *fp;

    printf("--- Registration ---\n");

    printf("Username: ");
    scanf("%49s", username);

    while(1)
    {
        upper = lower = special = 0;

        printf("Show Password? (1=Yes, 0=No): ");
        scanf("%d", &show);
        getchar();

        getPassword(password, show);

        if(strlen(password) < 6)
        {
            printf("Minimum 6 characters!\n");
            continue;
        }

        for(i = 0; password[i] != '\0'; i++)
        {
            if(password[i] >= 'A' && password[i] <= 'Z')
                upper = 1;

            if(password[i] >= 'a' && password[i] <= 'z')
                lower = 1;

            if(password[i] == '!' || password[i] == '@' ||
               password[i] == '#' || password[i] == '$')
                special = 1;
        }

        if(upper && lower && special)
            break;

        printf("Use uppercase, lowercase and special character!\n");
    }

    h = 0;

    for(i = 0; password[i] != '\0'; i++)
        h += password[i];

    fp = fopen("customer.csv", "a");

    if(fp == NULL)
    {
        printf("File Error!\n");
        return 0;
    }

    fprintf(fp, "%s,%lu\n", username, h);
    fclose(fp);

    printf("Registration Successful!\n");

    printf("\n--- Login ---\n");

    printf("Username: ");
    scanf("%49s", u);

    printf("Show Password? (1=Yes, 0=No): ");
    scanf("%d", &show);
    getchar();

    getPassword(pass, show);

    h = 0;

    for(i = 0; pass[i] != '\0'; i++)
        h += pass[i];

    fp = fopen("customer.csv", "r");

    if(fp == NULL)
    {
        printf("File Error!\n");
        return 0;
    }

    found = 0;

    while(fscanf(fp, " %49[^,],%lu", name, &saved) == 2)
    {
        if(strcmp(u, name) == 0 && h == saved)
        {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if(found)
    {
        printf("\nLogin Successful!\n");
        dashboard(u);
    }
    else
        printf("\nLogin Failed!\n");

    return 0;
}
