
#ifndef STOCK_H
#define STOCK_H

#define MAX_ITEMS 100
#define NAME_LENGTH 50
#define CATEGORY_LENGTH 30
#define LOW_STOCK_LEVEL 5

extern char itemNames[MAX_ITEMS][NAME_LENGTH];
extern char categories[MAX_ITEMS][CATEGORY_LENGTH];
extern int quantities[MAX_ITEMS];
extern double unitPrices[MAX_ITEMS];
extern int itemCount;

void addStockItem(const char name[], const char category[],
                  int quantity, double unitPrice);

void displayStockItems(void);

void updateStockQuantity(int itemNumber, int newQuantity);

void increaseStockQuantity(int itemNumber, int amount);

void decreaseStockQuantity(int itemNumber, int amount);

void updateStockPrice(int itemNumber, double newPrice);

void deleteStockItem(int itemNumber);

void searchStockByName(const char searchName[]);

double calculateTotalValue(void);

int countLowStock(void);

#endif
