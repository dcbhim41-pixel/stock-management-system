#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "stock.h"

void readInput(char input[], int size)
{
    size_t length;
    int ch;

    if (fgets(input, size, stdin) == NULL)
    {
        printf("\nInput stream closed. Exiting application safely.\n");
        exit(EXIT_SUCCESS);
    }

    length = strlen(input);

    if (length > 0 && input[length - 1] == '\n')
    {
        input[length - 1] = '\0';
    }
    else
    {
        ch = getchar();

        if (ch != '\n' && ch != EOF)
        {
            printf("Input is too long. Extra characters were ignored.\n");

            while (ch != '\n' && ch != EOF)
            {
                ch = getchar();
            }
        }
    }

    while (isspace((unsigned char)input[0]))
    {
        memmove(input, input + 1, strlen(input));
    }

    length = strlen(input);

    while (length > 0 && isspace((unsigned char)input[length - 1]))
    {
        input[length - 1] = '\0';
        length--;
    }
}

int getInteger(const char message[])
{
    char input[100];
    char *end;
    long number;

    while (1)
    {
        printf("%s", message);
        readInput(input, sizeof(input));

        errno = 0;
        number = strtol(input, &end, 10);

        if (input[0] != '\0' &&
            end != input &&
            *end == '\0' &&
            errno != ERANGE &&
            number >= INT_MIN &&
            number <= INT_MAX)
        {
            return (int)number;
        }

        printf("Invalid input. Please enter a whole number.\n");
    }
}

double getDecimal(const char message[])
{
    char input[100];
    char *end;
    double number;

    while (1)
    {
        printf("%s", message);
        readInput(input, sizeof(input));

        errno = 0;
        number = strtod(input, &end);

        if (input[0] != '\0' &&
            end != input &&
            *end == '\0' &&
            errno != ERANGE &&
            number >= 0 &&
            number <= 1000000000000.0)
        {
            return number;
        }

        printf("Invalid input. Enter a valid non-negative price.\n");
    }
}

void getText(const char message[], char input[], int size)
{
    do
    {
        printf("%s", message);
        readInput(input, size);

        if (input[0] == '\0')
        {
            printf("This field cannot be empty. Please try again.\n");
        }

    } while (input[0] == '\0');
}

void displayOneItem(int index)
{
    double itemValue = quantities[index] * unitPrices[index];

    printf("\n----------------------------------------\n");
    printf("Item Number        : %d\n", index + 1);
    printf("Item Name          : %s\n", itemNames[index]);
    printf("Category           : %s\n", categories[index]);
    printf("Available Quantity : %d\n", quantities[index]);
    printf("Unit Price         : NPR %.2f\n", unitPrices[index]);
    printf("Total Item Value   : NPR %.2f\n", itemValue);

    printf("Stock Status       : %s\n",
           quantities[index] < LOW_STOCK_LEVEL
           ? "LOW STOCK" : "AVAILABLE");

    printf("----------------------------------------\n");
}

void addNewStock(void)
{
    char name[NAME_LENGTH];
    char category[CATEGORY_LENGTH];

    int quantity;
    double price;

    if (itemCount >= MAX_ITEMS)
    {
        printf("\nStock list is full. Maximum %d items are allowed.\n",
               MAX_ITEMS);
        return;
    }

    printf("\n========== ADD NEW STOCK ITEM ==========\n");

    getText("Enter item name: ", name, sizeof(name));
    getText("Enter category: ", category, sizeof(category));

    do
    {
        quantity = getInteger("Enter opening quantity: ");

        if (quantity < 0)
        {
            printf("Quantity cannot be negative.\n");
        }

    } while (quantity < 0);

    price = getDecimal("Enter unit price (NPR): ");

    addStockItem(name, category, quantity, price);
}

void updateStock(void)
{
    int itemNumber;
    int choice;
    int amount;
    int newQuantity;

    double newPrice;

    if (itemCount == 0)
    {
        printf("\nNo stock items are available to update.\n");
        return;
    }

    displayStockItems();

    itemNumber = getInteger("\nEnter item number to update: ");

    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number. No changes were made.\n");
        return;
    }

    printf("\n========== UPDATE STOCK DETAILS ==========\n");

    printf("Selected Item: %s\n", itemNames[itemNumber - 1]);

    printf("Current Quantity: %d\n",
           quantities[itemNumber - 1]);

    printf("Current Unit Price: NPR %.2f\n",
           unitPrices[itemNumber - 1]);

    printf("------------------------------------------\n");
    printf("1. Increase Stock Quantity\n");
    printf("2. Decrease Stock Quantity\n");
    printf("3. Set New Stock Quantity\n");
    printf("4. Update Unit Price\n");
    printf("5. Return to Main Menu\n");
    printf("------------------------------------------\n");

    choice = getInteger("Choose an update option (1-5): ");

    switch (choice)
    {
        case 1:

            do
            {
                amount = getInteger("Enter quantity to add: ");

                if (amount <= 0)
                {
                    printf("Enter a quantity greater than zero.\n");
                }

            } while (amount <= 0);

            if (quantities[itemNumber - 1] > INT_MAX - amount)
            {
                printf("The resulting quantity is too large.\n");
                return;
            }

            increaseStockQuantity(itemNumber, amount);
            break;

        case 2:

            do
            {
                amount = getInteger("Enter quantity to remove: ");

                if (amount <= 0)
                {
                    printf("Enter a quantity greater than zero.\n");
                }
                else if (amount > quantities[itemNumber - 1])
                {
                    printf("You cannot remove more than the available quantity (%d).\n",
                           quantities[itemNumber - 1]);
                }

            } while (amount <= 0 ||
                     amount > quantities[itemNumber - 1]);

            decreaseStockQuantity(itemNumber, amount);
            break;

        case 3:

            do
            {
                newQuantity = getInteger("Enter the new total quantity: ");

                if (newQuantity < 0)
                {
                    printf("Quantity cannot be negative.\n");
                }

            } while (newQuantity < 0);

            updateStockQuantity(itemNumber, newQuantity);
            break;

        case 4:

            newPrice = getDecimal("Enter the new unit price (NPR): ");

            updateStockPrice(itemNumber, newPrice);
            break;

        case 5:

            printf("\nUpdate cancelled. Returning to main menu.\n");
            break;

        default:

            printf("\nInvalid update option. No changes were made.\n");
    }
}

void displayLowStock(void)
{
    int i;
    int found = 0;

    printf("\n================ LOW STOCK REPORT ================\n");

    if (itemCount == 0)
    {
        printf("No stock records are available.\n");
        return;
    }

    printf("%-6s %-20s %-16s %-10s %-14s\n",
           "No.", "Item Name", "Category", "Quantity", "Unit Price");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < itemCount; i++)
    {
        if (quantities[i] < LOW_STOCK_LEVEL)
        {
            printf("%-6d %-20.20s %-16.16s %-10d NPR %-10.2f\n",
                   i + 1,
                   itemNames[i],
                   categories[i],
                   quantities[i],
                   unitPrices[i]);

            found++;
        }
    }

    printf("---------------------------------------------------------------\n");

    if (found == 0)
    {
        printf("There are no low-stock items.\n");
    }

    printf("Low-stock threshold  : Below %d units\n",
           LOW_STOCK_LEVEL);

    printf("Total low-stock items: %d\n", found);

    printf("===================================================\n");
}

void displayStockValue(void)
{
    int i;
    int totalQuantity = 0;

    int lowStockCount;

    double totalValue = 0.0;

    printf("\n================ STOCK VALUE REPORT ================\n");

    if (itemCount == 0)
    {
        printf("No stock items are available to calculate.\n");
        printf("====================================================\n");
        return;
    }

    printf("%-5s %-18s %-9s %-13s %-15s\n",
           "No.", "Item Name", "Quantity", "Unit Price", "Item Value");

    printf("----------------------------------------------------------------\n");

    for (i = 0; i < itemCount; i++)
    {
        double itemValue = quantities[i] * unitPrices[i];

        printf("%-5d %-18.18s %-9d NPR %-9.2f NPR %-10.2f\n",
               i + 1,
               itemNames[i],
               quantities[i],
               unitPrices[i],
               itemValue);

        totalQuantity += quantities[i];
        totalValue += itemValue;
    }

    lowStockCount = countLowStock();

    printf("----------------------------------------------------------------\n");
    printf("                    STOCK SUMMARY\n");

    printf("Registered Stock Items : %d\n", itemCount);
    printf("Total Stock Quantity   : %d\n", totalQuantity);
    printf("Low-Stock Items        : %d\n", lowStockCount);

    printf("Total Stock Value      : NPR %.2f\n", totalValue);

    printf("====================================================\n");
}

void searchStock(void)
{
    int choice;
    int itemNumber;

    char searchName[NAME_LENGTH];

    if (itemCount == 0)
    {
        printf("\nNo stock items are available to search.\n");
        return;
    }

    printf("\n============== SEARCH STOCK ==============\n");

    printf("1. Search by Item Number\n");
    printf("2. Search by Item Name\n");
    printf("3. Return to Main Menu\n");

    choice = getInteger("Choose search option (1-3): ");

    if (choice == 1)
    {
        itemNumber = getInteger("Enter item number: ");

        if (itemNumber >= 1 && itemNumber <= itemCount)
        {
            displayOneItem(itemNumber - 1);
        }
        else
        {
            printf("\nNo item exists with that number.\n");
        }
    }
    else if (choice == 2)
    {
        getText("Enter item name to search: ",
                searchName, sizeof(searchName));

        searchStockByName(searchName);
    }
    else if (choice == 3)
    {
        printf("\nReturning to main menu.\n");
    }
    else
    {
        printf("\nInvalid search option.\n");
    }
}

void removeStock(void)
{
    int itemNumber;
    int confirm;

    if (itemCount == 0)
    {
        printf("\nNo stock items are available to delete.\n");
        return;
    }

    displayStockItems();

    itemNumber = getInteger("\nEnter item number to delete: ");

    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number. No item was deleted.\n");
        return;
    }

    printf("\nSelected item: %s\n", itemNames[itemNumber - 1]);

    confirm = getInteger("Enter 1 to confirm deletion or 0 to cancel: ");

    if (confirm == 1)
    {
        deleteStockItem(itemNumber);
    }
    else
    {
        printf("\nDeletion cancelled.\n");
    }
}

void displayMenu(void)
{
    printf("\n================================================\n");
    printf("             STOCK MANAGEMENT SYSTEM\n");
    printf("================================================\n");

    printf("1. Add New Stock Item\n");
    printf("2. Display Stock Items and Summary\n");
    printf("3. Update Stock Details\n");
    printf("4. Identify Low Stock\n");
    printf("5. Calculate Stock Value and Summary\n");
    printf("6. Exit Application\n");
    printf("7. Search Stock Items\n");
    printf("8. Delete Stock Item\n");

    printf("================================================\n");
}

int main(void)
{
    int choice;

    printf("\nWelcome to the Stock Management System!\n");

    while (1)
    {
        displayMenu();

        choice = getInteger("Enter your choice (1-8): ");

        switch (choice)
        {
            case 1:
                addNewStock();
                break;

            case 2:
                displayStockItems();
                break;

            case 3:
                updateStock();
                break;

            case 4:
                displayLowStock();
                break;

            case 5:
                displayStockValue();
                break;

            case 6:
                printf("\nThank you for using the Stock Management System.\n");
                printf("Application closed safely.\n");
                return 0;

            case 7:
                searchStock();
                break;

            case 8:
                removeStock();
                break;

            default:
                printf("\nInvalid menu choice. Please select an option from 1 to 8.\n");
        }
    }
}
