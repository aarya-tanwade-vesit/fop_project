#include <stdio.h>
#include "FD.h"
#include "user.h"
#include "transactions.h"
#include "sendmoney.h"
#include "utility.h"
#include "colors.h"

struct User users[MAX_USERS];
int userCount = 0;
struct User* currentUser;

int main() {

    clearScreen();
    enableColors();
    spinner(1000);
    clearScreen();

    static struct User dummyUser = {"Test User", "1234567890", "test@example.com", "9999999999", 10000};
    static int initialized = 0;
    
    if (!initialized) {
        currentUser = &dummyUser;
        initialized = 1;
    }

    printTitle("============================================\n");
    printTitle("        APNA BANK - Banking System        \n");
    printTitle("============================================\n\n");

    printWelcomeScreen("Welcome to APNA BANK\n\n");

    printf("------------------------------------------\n");
    printInfo(" Main Menu\n");
    printf("------------------------------------------\n\n");

    printDisplay("1. Fixed Deposit (FD)\n");
    printDisplay("2. Transactions\n");
    printDisplay("3. Send Money\n");
    printDisplay("4. Check Balance\n");
    printDisplay("5. Exit\n\n");

    printDisplay("Enter your choice: ");
    int choice = getIntInput();

    switch (choice) {
    case 1: 
        FD_Menu();
        break;
    case 2: 
        transactionsMenu();
        break;
    case 3: 
        sendMoney();
        break;
    case 4: 
        clearScreen();
        enableColors();
        
        printTitle("Check Balance\n\n");
        
        printf("------------------------------------------\n");
        printInfo(" Account Balance\n");
        printf("------------------------------------------\n\n");
        
        printf(CYAN "Current Balance: Rs. %d\n\n" RESET, currentUser->balance);
        
        printf("------------------------------------------\n");
        
        pauseScreen();
        main();
        break;
    case 5: 
        clearScreen();
        printDisplay("\nAre you sure you want to exit? (Y/N): ");
        char confirm = getCharInput();
        if (confirm == 'Y' || confirm == 'y') {
            clearScreen();
            printSuccess("\nThank you for using APNA BANK!\n");
            printInfo("Visit again soon!\n\n");
            pauseScreen();
            spinner(1000);
            clearScreen();
            return 0;
        }
        main();
        break;
    default: 
        printError("Invalid choice\n");
        pauseScreen();
        main();
        break;
    }
    
    return 0;
}
