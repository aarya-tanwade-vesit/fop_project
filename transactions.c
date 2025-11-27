#include "transactions.h"

#include "colors.h"
#include "user.h"
#include "utility.h"
#include <stdio.h>
#include <stdlib.h>

// Forward declaration of main
int main();


void transactionsMenu(void){
    clearScreen();
    enableColors();
    
    printTitle("Transactions\n\n");
    
    printf("------------------------------------------\n");
    printInfo(" Manage your account transactions\n");
    printf("------------------------------------------\n\n");
    
    printDisplay("1. Deposit Money\n");
    printDisplay("2. Withdraw Money\n");
    printDisplay("3. Check Balance\n");
    printDisplay("4. Back to Main Menu\n\n");
    
    printDisplay("Enter your choice: ");
    int choice = getIntInput();
    
    switch (choice) {
    case 1: 
        depositMoney();
        break;
    case 2: 
        withdrawMoney();
        break;
    case 3: 
        checkBalance();
        break;
    case 4: 
        return main();
    default: 
        printError("Invalid choice\n");
        pauseScreen();
        transactionsMenu();
        break;
    }
}

void depositMoney(void) {
    clearScreen();
    enableColors();
    
    printTitle("Deposit Money\n");
    
    printDisplay("Enter amount to deposit: ");
    int amount = getIntInput();
    
    if(amount <= 0) {
        clearScreen();
        printError("Invalid amount!\n");
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    
    printf(BLUE "\nConfirm deposit of Rs. %d? (Y/N): " RESET, amount);
    char confirm = getCharInput();
    
    if(confirm == 'Y' || confirm == 'y') {
        clearScreen();
        spinner(1000);
        clearScreen();
        
        currentUser->balance += amount;
        


        printSuccess("Money Deposited Successfully!\n\n");
        printf("---------------------------\n");

        printInfo("Amount: Rs. %d\n", amount);
        printInfo("New Balance: Rs. %d\n", currentUser->balance);
        printf("---------------------------\n");
        
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    else if (confirm == 'N' || confirm == 'n') {
        clearScreen();
        printError("Deposit Cancelled!\n");
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    else {
        clearScreen();
        printError("Invalid Input!\n");
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
}

void withdrawMoney(void) {
    clearScreen();
    enableColors();
    
    printTitle("Withdraw Money\n");
    
    printInfo("Current Balance: Rs. %d\n\n", currentUser->balance);
    
    printDisplay("Enter amount to withdraw: ");
    int amount = getIntInput();
    
    if(amount <= 0) {
        clearScreen();
        printError("Invalid amount!\n");
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    
    if(amount > currentUser->balance) {
        clearScreen();
        printError("Insufficient balance!\n");
        printInfo("Available Balance: Rs. %d\n", currentUser->balance);
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    
    printf(BLUE "\nConfirm withdrawal of Rs. %d? (Y/N): " RESET, amount);
    char confirm = getCharInput();
    
    if(confirm == 'Y' || confirm == 'y') {
        clearScreen();
        spinner(1000);
        clearScreen();
        
        currentUser->balance -= amount;
        

        
        printSuccess("Money Withdrawn Successfully!\n\n");
        printf("---------------------------\n");

        printInfo("Amount: Rs. %d\n", amount);
        printInfo("Remaining Balance: Rs. %d\n", currentUser->balance);
        printf("---------------------------\n");
        
        if (currentUser->balance < 5000 && currentUser->balance >= 2000) {
            printf("\n");
            printWarning("Low Balance Alert: Only Rs. %d remaining!\n", currentUser->balance);
            printWarning("Minimum balance required: Rs. 2000\n");
        }
        
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
    else {
        clearScreen();
        printError("Withdrawal Cancelled!\n");
        pauseScreen();
        return transactionsMenu(); // Go back to menu
    }
}

void checkBalance(void) {
    clearScreen();
    enableColors();
    
    printTitle("Check Balance\n\n");
    
    printf("------------------------------------------\n");
    printInfo(" Account Balance\n");
    printf("------------------------------------------\n\n");
    
    printInfo("Current Balance: Rs. %d\n\n", currentUser->balance);
    
    printf("------------------------------------------\n");
    
    pauseScreen();
    return transactionsMenu(); // Go back to menu
}
