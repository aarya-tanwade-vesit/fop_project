#include "sendmoney.h"
#include "colors.h"
#include "user.h"
#include "utility.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Forward declaration of main to avoid implicit declaration warning
int main();

// Global counter for transaction IDs
static int txnCounter = 1;


int validateUPI(char* vpa) { 
    //vpa is Virtual Payment Address

    // Check if UPI ID is at least 5 characters long
    if (strlen(vpa) < 5) {
        return 0;
    }
    
    // Check if UPI ID contains @ symbol - new
    if (strchr(vpa, '@') == NULL) {
        return 0;
    }
    
    return 1;
}

// Helper function to generate transaction ID
void generateTxnID(char* txnID) {
    printDisplay("Transaction in progress...");
    spinner(1000);
    clearScreen();
    
    // Generate random 4-digit number (1000-9999)
    int randomNum = (rand() % 9000) + 1000;

    sprintf(txnID, "TXN-%d", randomNum);
    
    
    clearScreen();
    
    txnCounter++;  // Increment counter for next time
}

void sendMoney(void) {
    clearScreen();
    enableColors();
    
    printTitle("Send Money\n\n");
    
    printf("------------------------------------------\n");
    printInfo(" Choose Payment Method\n");
    printf("------------------------------------------\n\n");

    printDisplay("1. UPI Transfer (Instant)\n");
    printDisplay("2. Back to Main Menu\n\n");
    
    printDisplay("Enter your choice: ");
    int choice = getIntInput();
    
    switch (choice) {
    case 1: 
        UPI();
        break;
    case 2: 
        main();
        return;
    default: 
        printError("Invalid choice\n");
        pauseScreen();
        sendMoney();
        break;
    }
}

void UPI(void) {
    clearScreen();
    enableColors();
    
    printTitle("UPI Transfer\n\n");

    printf("------------------------------------------\n");
    printInfo(" UPI Limit: Rs. 1,00,000 per day\n");
    printInfo(" Transfer Type: Instant\n");
    printf("------------------------------------------\n");
    printInfo(" Current Balance: Rs. %d\n", currentUser->balance);
    printf("------------------------------------------\n\n");
    
    // Get recipient UPI ID
    char vpa[50];
    printDisplay("Enter Recipient UPI ID: ");
    printInfo("   (Format: username@bank)\n");
     printDisplay("Enter: ");
    scanf("%s", vpa);
    
    // Validate UPI ID
    if (validateUPI(vpa) == 0) { // 0 means false or invalid
        clearScreen();
        printError("Invalid UPI ID format!\n");
        printWarning("UPI ID must be in format: username@bankname\n");
        printInfo("Example: aarya@oksbi, user@okicici\n");
        pauseScreen();
        return sendMoney();
    }
    
    
    // Get amount
    printDisplay("\nEnter amount to send (Rs.): ");
    int amount = getIntInput();
    
    // Validate amount
    if (amount <= 0) {
        clearScreen();
        printError("Invalid amount!\n");
        pauseScreen();
        return sendMoney();
    }
    
    // Check UPI daily limit (1 Lakh)
    if (amount > 100000) {
        clearScreen();
        printError("Amount exceeds UPI daily limit of Rs. 1,00,000!\n");
        printInfo("Maximum allowed: Rs. 1,00,000\n");
        pauseScreen();
        return sendMoney();
    }
    
    // Check sufficient balance
    if (amount > currentUser->balance) {
        clearScreen();
        printError("Insufficient balance!\n");
        printInfo("Your balance: Rs. %d\n", currentUser->balance);
        printInfo("Required: Rs. %d\n", amount);
        pauseScreen();
        return sendMoney();
    }
    
    // Check minimum balance after transfer
    if ((currentUser->balance - amount) < 2000) {
        clearScreen();
        printError("Cannot send! Minimum balance of Rs. 2000 must be maintained.\n");
        printInfo("Your balance: Rs. %d\n", currentUser->balance);
        printInfo("Amount to send: Rs. %d\n", amount);
        printInfo("Balance after transfer: Rs. %d\n", currentUser->balance - amount);
        pauseScreen();
        return sendMoney();
    }
    
    // Show confirmation screen
    clearScreen();
    printTitle("Confirm Transfer\n");
    printf("---------------------------\n");
    printInfo("To: %s\n", vpa);
    printInfo("Amount: Rs. %d\n", amount);
    printInfo("Payment Method: UPI (Instant)\n");
    printInfo("New Balance: Rs. %d\n", currentUser->balance - amount);
    printf("---------------------------\n");
    
    printf(RED "\nProceed with transfer? (Y/N): " RESET);
    char confirm = getCharInput();
    
    if (confirm == 'Y' || confirm == 'y') {
        clearScreen();
        spinner(1000);
        clearScreen();
        
        // Deduct amount from balance
        currentUser->balance -= amount;
        
        // Generate transaction ID
        char txnID[30];
        generateTxnID(txnID);
        
        // Show success
        printSuccess("Money Sent Successfully!\n\n");
        printf("---------------------------\n");
        printInfo("Transaction ID: %s\n", txnID);
        printInfo("Amount Sent: Rs. %d\n", amount);
        printInfo("To: %s\n", vpa);
        printInfo("Method: UPI (Instant)\n");
        printInfo("Remaining Balance: Rs. %d\n", currentUser->balance);
        printf("---------------------------\n");
        printWarning("\nPlease save your Transaction ID for future reference.\n");
        
        pauseScreen();
        return sendMoney();
    }
    else if (confirm == 'N' || confirm == 'n') {
        clearScreen();
        printError("Transfer Cancelled!\n");
        pauseScreen();
        return sendMoney();
    }
    else {
        clearScreen();
        printError("Invalid Input!\n");
        pauseScreen();
        return sendMoney();
    }
}
