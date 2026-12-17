
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "stock.h"

char itemNames[MAX_ITEMS][NAME_LENGTH];
char categories[MAX_ITEMS][CATEGORY_LENGTH];
int quantities[MAX_ITEMS];
double unitPrices[MAX_ITEMS];

int itemCount = 0;

void addStockItem(const char name[], const char category[],
                  int quantity, double unitPrice)
{
    if (itemCount >= MAX_ITEMS)
    {
        printf("\nStock list is full. Cannot add more items.\n");
        return;
    }

    if (name[0] == '\0' || category[0] == '\0')
    {
        printf("\nItem name and category cannot be empty.\n");
        return;
    }

    if (quantity < 0 || unitPrice < 0)
    {
        printf("\nQuantity and price cannot be negative.\n");
        return;
    }

    strcpy(itemNames[itemCount], name);
    strcpy(categories[itemCount], category);
    quantities[itemCount] = quantity;
    unitPrices[itemCount] = unitPrice;

    itemCount++;

    printf("\nStock item added successfully.\n");
}

void displayStockItems(void)
{
    int i;
    int totalQuantity = 0;
    int lowStockCount = 0;
    double totalValue = 0.0;

    if (itemCount == 0)
    {
        printf("\nNo stock items are available.\n");
        return;
    }

    printf("\n========================== STOCK INVENTORY ==========================\n");

    printf("%-5s %-18s %-15s %-9s %-13s %-14s %-12s\n",
           "No.", "Item Name", "Category", "Quantity",
           "Unit Price", "Item Value", "Status");

    printf("------------------------------------------------------------------------\n");

    for (i = 0; i < itemCount; i++)
    {
        double itemValue = quantities[i] * unitPrices[i];

        const char *status =
            quantities[i] < LOW_STOCK_LEVEL ? "LOW STOCK" : "AVAILABLE";

        printf("%-5d %-18.18s %-15.15s %-9d NPR %-9.2f NPR %-10.2f %-12s\n",
               i + 1,
               itemNames[i],
               categories[i],
               quantities[i],
               unitPrices[i],
               itemValue,
               status);

        totalQuantity += quantities[i];
        totalValue += itemValue;

        if (quantities[i] < LOW_STOCK_LEVEL)
        {
            lowStockCount++;
        }
    }

    printf("------------------------------------------------------------------------\n");
    printf("                         INVENTORY SUMMARY\n");
    printf("Registered Stock Items : %d\n", itemCount);
    printf("Total Stock Quantity   : %d\n", totalQuantity);
    printf("Low-Stock Items        : %d\n", lowStockCount);
    printf("Total Stock Value      : NPR %.2f\n", totalValue);
    printf("========================================================================\n");
}

void updateStockQuantity(int itemNumber, int newQuantity)
{
    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number.\n");
        return;
    }

    if (newQuantity < 0)
    {
        printf("\nQuantity cannot be negative.\n");
        return;
    }

    quantities[itemNumber - 1] = newQuantity;

    printf("\nStock quantity updated successfully.\n");
    printf("New available quantity: %d\n", newQuantity);
}

void increaseStockQuantity(int itemNumber, int amount)
{
    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number.\n");
        return;
    }

    if (amount <= 0 || quantities[itemNumber - 1] > 2147483647 - amount)
    {
        printf("\nInvalid quantity increase.\n");
        return;
    }

    quantities[itemNumber - 1] += amount;

    printf("\nStock quantity increased successfully.\n");
    printf("New available quantity: %d\n",
           quantities[itemNumber - 1]);
}

void decreaseStockQuantity(int itemNumber, int amount)
{
    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number.\n");
        return;
    }

    if (amount <= 0 || amount > quantities[itemNumber - 1])
    {
        printf("\nInvalid quantity reduction.\n");
        return;
    }

    quantities[itemNumber - 1] -= amount;

    printf("\nStock quantity decreased successfully.\n");
    printf("New available quantity: %d\n",
           quantities[itemNumber - 1]);
}

void updateStockPrice(int itemNumber, double newPrice)
{
    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number.\n");
        return;
    }

    if (newPrice < 0)
    {
        printf("\nPrice cannot be negative.\n");
        return;
    }

    unitPrices[itemNumber - 1] = newPrice;

    printf("\nStock unit price updated successfully.\n");
}

void deleteStockItem(int itemNumber)
{
    int i;
    int index = itemNumber - 1;

    if (itemNumber < 1 || itemNumber > itemCount)
    {
        printf("\nInvalid item number.\n");
        return;
    }

    for (i = index; i < itemCount - 1; i++)
    {
        strcpy(itemNames[i], itemNames[i + 1]);
        strcpy(categories[i], categories[i + 1]);

        quantities[i] = quantities[i + 1];
        unitPrices[i] = unitPrices[i + 1];
    }

    itemCount--;

    printf("\nStock item deleted successfully.\n");
}

void searchStockByName(const char searchName[])
{
    int i;
    int j;
    int matches = 0;

    char itemNameLower[NAME_LENGTH];
    char searchLower[NAME_LENGTH];

    for (i = 0; searchName[i] != '\0' && i < NAME_LENGTH - 1; i++)
    {
        searchLower[i] =
            (char)tolower((unsigned char)searchName[i]);
    }

    searchLower[i] = '\0';

    printf("\n====================== SEARCH RESULTS ======================\n");

    for (i = 0; i < itemCount; i++)
    {
        for (j = 0; itemNames[i][j] != '\0' && j < NAME_LENGTH - 1; j++)
        {
            itemNameLower[j] =
                (char)tolower((unsigned char)itemNames[i][j]);
        }

        itemNameLower[j] = '\0';

        if (strstr(itemNameLower, searchLower) != NULL)
        {
            printf("\nItem Number        : %d\n", i + 1);
            printf("Item Name          : %s\n", itemNames[i]);
            printf("Category           : %s\n", categories[i]);
            printf("Available Quantity : %d\n", quantities[i]);
            printf("Unit Price         : NPR %.2f\n", unitPrices[i]);

            printf("Total Item Value   : NPR %.2f\n",
                   quantities[i] * unitPrices[i]);

            printf("Stock Status       : %s\n",
                   quantities[i] < LOW_STOCK_LEVEL
                   ? "LOW STOCK" : "AVAILABLE");

            matches++;
        }
    }

    if (matches == 0)
    {
        printf("No matching stock items found.\n");
    }

    printf("============================================================\n");
}

double calculateTotalValue(void)
{
    int i;
    double total = 0.0;

    for (i = 0; i < itemCount; i++)
    {
        total += quantities[i] * unitPrices[i];
    }

    return total;
}

int countLowStock(void)
{
    int i;
    int count = 0;

    for (i = 0; i < itemCount; i++)
    {
        if (quantities[i] < LOW_STOCK_LEVEL)
        {
            count++;
        }
    }

    return count;
}
