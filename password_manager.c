#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

struct Account
{
    char website[50];
    char username[50];
    char password[50];
};

struct Account accounts[MAX];
int total = 0;
char masterPassword[50];

/* Encrypt or decrypt data using the XOR method */
void encryptData(unsigned char data[], int size, char key[])
{
    int i;

    for (i = 0; i < size; i++)
    {
        data[i] = data[i] ^ key[i % strlen(key)];
    }
}

/* Save all accounts in an encrypted file */
void saveAccounts()
{
    FILE *fp;
    int i;
    unsigned char data[sizeof(struct Account)];

    fp = fopen("accounts.dat", "wb");

    if (fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    fwrite(&total, sizeof(int), 1, fp);

    for (i = 0; i < total; i++)
    {
        memcpy(data, &accounts[i], sizeof(struct Account));
        encryptData(data, sizeof(struct Account), masterPassword);
        fwrite(data, sizeof(struct Account), 1, fp);
    }

    fclose(fp);
}

/* Load and decrypt accounts from the file */
void loadAccounts()
{
    FILE *fp;
    int i;
    unsigned char data[sizeof(struct Account)];

    fp = fopen("accounts.dat", "rb");

    if (fp == NULL)
    {
        total = 0;
        return;
    }

    fread(&total, sizeof(int), 1, fp);

    if (total < 0 || total > MAX)
    {
        total = 0;
        fclose(fp);
        return;
    }

    for (i = 0; i < total; i++)
    {
        if (fread(data, sizeof(struct Account), 1, fp) != 1)
        {
            total = i;
            break;
        }

        encryptData(data, sizeof(struct Account), masterPassword);
        memcpy(&accounts[i], data, sizeof(struct Account));
    }

    fclose(fp);
}

/* Read the master password or create the first one */
void setupMasterPassword()
{
    FILE *fp;

    fp = fopen("master.txt", "r");

    if (fp == NULL)
    {
        strcpy(masterPassword, "admin123");

        fp = fopen("master.txt", "w");
        if (fp != NULL)
        {
            fprintf(fp, "%s", masterPassword);
            fclose(fp);
        }

        printf("First-time setup complete.\n");
        printf("Your starting master password is: admin123\n");
    }
    else
    {
        fscanf(fp, "%49s", masterPassword);
        fclose(fp);
    }
}

/* Check the master password */
int login()
{
    char enteredPassword[50];
    int attempts;

    for (attempts = 1; attempts <= 3; attempts++)
    {
        printf("\nEnter master password: ");
        scanf("%49s", enteredPassword);

        if (strcmp(enteredPassword, masterPassword) == 0)
        {
            printf("Login successful!\n");
            return 1;
        }
        else
        {
            printf("Wrong password. Attempts left: %d\n", 3 - attempts);
        }
    }

    return 0;
}

/* Add a new account */
void addAccount()
{
    if (total == MAX)
    {
        printf("Account storage is full!\n");
        return;
    }

    printf("Enter website name: ");
    scanf("%49s", accounts[total].website);

    printf("Enter username: ");
    scanf("%49s", accounts[total].username);

    printf("Enter password: ");
    scanf("%49s", accounts[total].password);

    total++;
    saveAccounts();

    printf("Account added successfully!\n");
}

/* Display all saved accounts */
void viewAccounts()
{
    int i;

    if (total == 0)
    {
        printf("No accounts saved yet.\n");
        return;
    }

    for (i = 0; i < total; i++)
    {
        printf("\nAccount %d\n", i + 1);
        printf("Website: %s\n", accounts[i].website);
        printf("Username: %s\n", accounts[i].username);
        printf("Password: %s\n", accounts[i].password);
    }
}

/* Search for an account by website */
void searchAccount()
{
    char searchWebsite[50];
    int i, found = 0;

    printf("Enter website to search: ");
    scanf("%49s", searchWebsite);

    for (i = 0; i < total; i++)
    {
        if (strcmp(accounts[i].website, searchWebsite) == 0)
        {
            printf("\nWebsite: %s\n", accounts[i].website);
            printf("Username: %s\n", accounts[i].username);
            printf("Password: %s\n", accounts[i].password);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("Account not found.\n");
    }
}

/* Update an existing account */
void updateAccount()
{
    char searchWebsite[50];
    int i, found = 0;

    printf("Enter website to update: ");
    scanf("%49s", searchWebsite);

    for (i = 0; i < total; i++)
    {
        if (strcmp(accounts[i].website, searchWebsite) == 0)
        {
            printf("Enter new username: ");
            scanf("%49s", accounts[i].username);

            printf("Enter new password: ");
            scanf("%49s", accounts[i].password);

            saveAccounts();
            printf("Account updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Account not found.\n");
    }
}

/* Delete an account */
void deleteAccount()
{
    char searchWebsite[50];
    int i, j, found = 0;

    printf("Enter website to delete: ");
    scanf("%49s", searchWebsite);

    for (i = 0; i < total; i++)
    {
        if (strcmp(accounts[i].website, searchWebsite) == 0)
        {
            for (j = i; j < total - 1; j++)
            {
                accounts[j] = accounts[j + 1];
            }

            total--;
            saveAccounts();
            printf("Account deleted successfully!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Account not found.\n");
    }
}

/* Change the master password */
void changeMasterPassword()
{
    char newPassword[50];

    printf("Enter new master password: ");
    scanf("%49s", newPassword);

    if (strlen(newPassword) < 4)
    {
        printf("Password must contain at least 4 characters.\n");
        return;
    }

    strcpy(masterPassword, newPassword);

    /* Save accounts again using the new encryption key */
    saveAccounts();

    FILE *fp = fopen("master.txt", "w");

    if (fp != NULL)
    {
        fprintf(fp, "%s", masterPassword);
        fclose(fp);
        printf("Master password changed successfully!\n");
    }
    else
    {
        printf("Could not save the new master password.\n");
    }
}

/* Generate a random password */
void generatePassword()
{
    char characters[] =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%&";

    char newPassword[13];
    int i;

    for (i = 0; i < 12; i++)
    {
        newPassword[i] = characters[rand() % (sizeof(characters) - 1)];
    }

    newPassword[12] = '\0';

    printf("Generated password: %s\n", newPassword);
}

/* Check password strength */
void checkStrength()
{
    char password[50];
    int i;
    int hasUpper = 0, hasLower = 0;
    int hasDigit = 0, hasSpecial = 0;

    printf("Enter a password to check: ");
    scanf("%49s", password);

    for (i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
            hasUpper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z')
            hasLower = 1;
        else if (password[i] >= '0' && password[i] <= '9')
            hasDigit = 1;
        else
            hasSpecial = 1;
    }

    if (strlen(password) >= 8 &&
        hasUpper == 1 && hasLower == 1 &&
        hasDigit == 1 && hasSpecial == 1)
    {
        printf("Strong password!\n");
    }
    else
    {
        printf("Weak password. Use 8+ characters with uppercase, lowercase, number and symbol.\n");
    }
}

int main()
{
    int choice;

    srand(time(NULL));

    printf("=================================\n");
    printf("       PASSWORD MANAGER\n");
    printf("=================================\n");

    setupMasterPassword();

    if (login() == 0)
    {
        printf("Too many wrong attempts. Exiting...\n");
        return 0;
    }

    loadAccounts();

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Account\n");
        printf("2. View All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Update Account\n");
        printf("5. Delete Account\n");
        printf("6. Change Master Password\n");
        printf("7. Generate Random Password\n");
        printf("8. Check Password Strength\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addAccount();
                break;

            case 2:
                viewAccounts();
                break;

            case 3:
                searchAccount();
                break;

            case 4:
                updateAccount();
                break;

            case 5:
                deleteAccount();
                break;

            case 6:
                changeMasterPassword();
                break;

            case 7:
                generatePassword();
                break;

            case 8:
                checkStrength();
                break;

            case 9:
                printf("Thank you for using Password Manager!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
