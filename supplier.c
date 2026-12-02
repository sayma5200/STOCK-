
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#endif

struct Supplier {
    int id;
    char name[30], product[30];
};

// 4 Supplier Data
struct Supplier s[4] = {
    {201, "Karim", "Keyboard"},
    {202, "Hasan", "Mouse"},
    {203, "Rahim", "Monitor"},
    {204, "Sakib", "Printer"}
};

// 4 Product Data
int pid[4] = {101, 102, 103, 104};
char pname[4][20] = {"Keyboard", "Mouse", "Monitor", "Printer"};
int qty[4] = {50, 40, 20, 15};
float price[4] = {500, 300, 8000, 5000};

// Password Function
void password(char p[], int show) {
    int i = 0, ch;
    printf("Password: ");

#ifdef _WIN32
    while ((ch = _getch()) != 13) {
        if (ch == 8 && i > 0) {
            i--;
            printf("\b \b");
        }
        else if (ch >= 32 && ch <= 126 && i < 29) {
            p[i++] = ch;
            printf("%c", show ? ch : '*');
        }
    }
    p[i] = '\0';
    printf("\n");
#else
    fgets(p, 30, stdin);
    p[strcspn(p, "\n")] = '\0';
#endif
}

// Create CSV
void createFiles() {
    FILE *fp = fopen("suppliers.csv", "r");
    if (!fp) {
        fp = fopen("suppliers.csv", "w");
        if (fp) {
            fprintf(fp, "ID,Name,Product\n");
            for (int i = 0; i < 4; i++)
                fprintf(fp, "%d,%s,%s\n",
                    s[i].id, s[i].name, s[i].product);
            fclose(fp);
        }
    } else fclose(fp);

    fp = fopen("supplier_login.csv", "a+");
    if (fp) {
        fseek(fp, 0, SEEK_END);
        if (ftell(fp) == 0)
            fprintf(fp, "ID,Username,Password\n");
        fclose(fp);
    }
}

// Registration
void registration() {
    char name[30], product[30], user[30], pass[30];
    FILE *fp;
    int id = 200, show;

    printf("\n--- Supplier Registration ---\n");
    printf("Name: ");
    scanf(" %29[^\n]", name);
    printf("Product: ");
    scanf(" %29[^\n]", product);
    printf("Username: ");
    scanf("%29s", user);

    printf("Show Password? (1=Yes, 0=No): ");
    scanf("%d", &show);
    if (show != 1) show = 0;

    password(pass, show);

    fp = fopen("suppliers.csv", "a+");
    if (!fp) return;

    char line[100], n[30], pr[30];
    int x;

    rewind(fp);
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp))
        if (sscanf(line, "%d,%29[^,],%29[^\n]",
                   &x, n, pr) == 3 && x > id)
            id = x;

    fclose(fp);
    id++;

    fp = fopen("suppliers.csv", "a");
    if (!fp) return;
    fprintf(fp, "%d,%s,%s\n", id, name, product);
    fclose(fp);

    fp = fopen("supplier_login.csv", "a");
    if (!fp) return;
    fprintf(fp, "%d,%s,%s\n", id, user, pass);
    fclose(fp);

    printf("Registration Successful!\n");
    printf("Supplier ID: %d\n", id);
}

// Dashboard
void dashboard(int id, char user[]) {
    int ch, i;

    do {
        printf("\n--- Supplier Dashboard ---\n");
        printf("1. My Information\n");
        printf("2. Product Information\n");
        printf("3. Supply History\n");
        printf("4. Logout\n");
        printf("Enter Choice: ");
        scanf("%d", &ch);

        if (ch == 1) {
            printf("\n--- My Information ---\n");
            for (i = 0; i < 4; i++)
                if (s[i].id == id) {
                    printf("ID: %d\nName: %s\nProduct: %s\n",
                        s[i].id, s[i].name, s[i].product);
                    printf("Username: %s\n", user);
                    break;
                }
        }

        else if (ch == 2) {
            printf("\n--- Product Information ---\n");
            for (i = 0; i < 4; i++)
                printf("%d %s Quantity: %d Price: %.2f\n",
                    pid[i], pname[i], qty[i], price[i]);
        }

        else if (ch == 3) {
            printf("\n--- Supply History ---\n");
            printf("501 Karim Keyboard 20 Completed\n");
            printf("502 Hasan Mouse 30 Completed\n");
            printf("503 Rahim Monitor 10 Pending\n");
            printf("504 Sakib Printer 15 Completed\n");
        }

        else if (ch == 4)
            printf("Logout Successful!\n");

        else
            printf("Invalid Choice!\n");

    } while (ch != 4);
}

// Login
void login() {
    char user[30], pass[30], line[100];
    char u[30], p[30];
    int id, show, found = 0;

    printf("\n--- Supplier Login ---\n");
    printf("Username: ");
    scanf("%29s", user);

    printf("Show Password? (1=Yes, 0=No): ");
    scanf("%d", &show);
    if (show != 1 && show != 0) {
        printf("Invalid Choice!\n");
        return;
    }

    password(pass, show);

    FILE *fp = fopen("supplier_login.csv", "r");
    if (!fp) return;

    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d,%29[^,],%29[^\r\n]",
                   &id, u, p) == 3)
            if (strcmp(user, u) == 0 &&
                strcmp(pass, p) == 0) {
                found = 1;
                break;
            }
    }
    fclose(fp);

    if (found) {
        printf("Login Successful!\n");
        dashboard(id, user);
    }
    else
        printf("Login Failed!\n");
}

// Main
int main() {
    int ch;
    createFiles();

    do {
        printf("\n--- Supplier System ---\n");
        printf("1. Registration\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &ch);

        if (ch == 1) registration();
        else if (ch == 2) login();
        else if (ch == 3) printf("Thank You!\n");
        else printf("Invalid Choice!\n");

    } while (ch != 3);

    return 0;
}
