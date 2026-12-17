# Stock Management System

## 1. Project Description

The Stock Management System is a simple console-based application developed using the C programming language. It was created to make basic stock management easier by allowing users to add, view, update, search and delete stock records.

The application uses a menu-driven interface, so users can choose an operation by entering the corresponding menu number. It stores stock information in parallel arrays while the program is running.

The main aim of this project is to demonstrate how basic C programming concepts can be used to develop a practical application.

## 2. Features

The application includes the following features:

- **Add Stock Items:** Users can add new stock items by entering the item name, category, quantity and unit price.
- **Display Stock Items:** Displays the available stock records in a table, including item details, quantity, unit price and total value for each item.
- **Update Stock Details:** Allows users to increase or decrease the quantity of an item, set a new quantity or update its unit price.
- **Low Stock Detection:** Identifies items with a quantity below 5, making it easier to see which items may need restocking.
- **Stock Value Calculation:** Calculates the value of each item and the total value of all stock currently recorded.
- **Stock Summary:** Displays useful information such as the total number of registered items, total quantity and number of low-stock items.
- **Search Stock Items:** Users can search for an item using its item number or name.
- **Delete Stock Items:** Allows users to remove a stock record by entering its item number.
- **Safe Exit:** Users can close the application through the main menu.

## 3. Technologies and Tools

The following technologies and tools were used to develop the project:

- **Programming Language:** C
- **Compiler:** GCC
- **Code Editor:** Visual Studio Code
- **Standard Libraries:** stdio.h, stdlib.h, string.h, ctype.h and errno.h
- **Version Control:** Git

## 4. Project Structure

The project is organised into separate source and header files to keep the code easier to understand and maintain.

```text
StockManagementSystem/
│
├── main.c
├── stock.c
├── stock.h
├── README.md
│
└── .vscode/
    └── c_cpp_properties.json
```

### File Description

- **main.c:** Contains the main function, menu options, input handling and the overall flow of the application.
- **stock.c:** Contains the functions responsible for managing stock records, including adding, displaying, updating, searching, deleting and calculating stock values.
- **stock.h:** Contains the constants, shared array declarations and function prototypes used by the source files.
- **README.md:** Provides an overview of the project and explains how to compile and run the application.

## 5. Data Storage

The application uses parallel arrays to store information about stock items. Each array stores a particular type of information, and the values at the same index belong to the same stock item.

The arrays used in the program are:

- `itemNames` – stores the names of stock items.
- `categories` – stores the categories of stock items.
- `quantities` – stores the available quantities.
- `unitPrices` – stores the unit prices of items.

The system can hold a maximum of 100 stock items.

Stock records are stored in memory while the application is running. This means that the information is not saved permanently and will be cleared when the program is closed.

## 6. System Requirements

To compile and run the application, the following are required:

- Windows operating system
- Visual Studio Code or another C code editor
- GCC C compiler
- Terminal or command prompt

## 7. Compilation Instructions

First, open the `StockManagementSystem` project folder in Visual Studio Code.

Open the integrated terminal and make sure that the terminal is currently inside the project folder.

Run the following command to compile the source files:

```powershell
C:\msys64\ucrt64\bin\gcc.exe -std=c11 -Wall -Wextra -Wpedantic main.c stock.c -o StockManagement.exe
```

If there are no compilation errors, the executable file named `StockManagement.exe` will be created in the project folder.

## 8. Running the Application

Once compilation is complete, run the following command in the terminal:

```powershell
.\StockManagement.exe
```

The application will display the main menu. Users can then enter a menu number to access the required operation.

## 9. Menu Options

The main menu provides eight options:

| Option | Operation |
|---|---|
| 1 | Add New Stock Item |
| 2 | Display Stock Items and Summary |
| 3 | Update Stock Details |
| 4 | Identify Low Stock |
| 5 | Calculate Stock Value and Summary |
| 6 | Exit Application |
| 7 | Search Stock Items |
| 8 | Delete Stock Item |

When updating stock details, users can choose whether to increase the quantity, decrease it, set a new quantity or update the unit price.

## 10. Input Validation

Input validation is included to help prevent incorrect information from being entered into the system.

The application checks that:

- Item names and categories are not left empty.
- Stock quantities are not negative.
- Unit prices are not negative.
- Menu selections contain valid choices.
- Item numbers refer to existing stock records before an update or deletion is performed.
- The maximum limit of 100 stock items is not exceeded.

These checks help the application handle common input mistakes more appropriately.

## 11. Limitations

Although the application provides the main features required for basic stock management, it has a few limitations:

- Stock records are not saved permanently.
- All stock information is lost when the application is closed.
- The system supports a maximum of 100 stock items.
- The application uses a command-line interface rather than a graphical user interface.

These limitations are acceptable for the current project, which focuses on demonstrating fundamental C programming concepts.

## 12. Conclusion

The Stock Management System provides a practical example of how the C programming language can be used to develop a basic stock management application.

Through this project, concepts such as functions, parallel arrays, loops, conditional statements, input validation and switch-case selection have been applied to create a menu-driven program.

The application allows users to perform common stock management tasks, including adding items, updating quantities and prices, identifying low-stock items, searching records and calculating stock values. Overall, the project helped develop a better understanding of how different programming concepts work together in a practical application.