#include "FD.h"

#include "colors.h"
#include "user.h"
#include "utility.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Forward declaration of main
int main();

struct FD_Details fd[100];
int fdCount = 0;

void FD_Menu(void) {
    
    clearScreen();
    enableColors();

    printTitle("Fixed Deposit (FD)\n\n");
    
    printf("------------------------------------------\n");
    printInfo(" Manage your Fixed Deposits\n");
    printf("------------------------------------------\n\n");
    
    printDisplay("1. Create New FD\n");
    printDisplay("2. View FD Details\n");
    printDisplay("3. Close FD\n");
    printDisplay("4. Back to Main Menu\n\n");
    
    printDisplay("Enter your choice: ");

    int choice = getIntInput();

    switch (choice) {
    case 1: 
        createFD();
        break;
    case 2: 
        viewFD();
        break;
    case 3: 
        closeFD();
        break;
    case 4: 
        return main();
    default: 
        printError("Invalid choice\n");
        pauseScreen();
        FD_Menu();
        break;
}
}

void createFD(void) {

    clearScreen();
    enableColors();

    printTitle("Create FD\n");
printf("---------------------------\n");
    printInfo("Current Balance: Rs. %d\n", currentUser->balance);
printf("---------------------------\n");

    printDisplay("Enter the amount to deposit (Rs.): ");
    int amount = getIntInput();

    if(amount <= 0) {
        clearScreen();
        printError("Invalid amount!\n");
        pauseScreen();
        return createFD();
    }

    if(amount > currentUser->balance) {
        clearScreen();
        printError("Insufficient balance!\n");
        pauseScreen();
        return createFD();
    }

    // Check if minimum balance (Rs. 2000) will remain after FD creation
    if((currentUser->balance - amount) < 2000) {
        clearScreen();
        printError("Cannot create FD! Minimum balance of Rs. 2000 must be maintained.\n");
        printInfo("Your balance: Rs. %d\n", currentUser->balance);
        printInfo("FD amount: Rs. %d\n", amount);
        printInfo("Remaining balance would be: Rs. %d\n", currentUser->balance - amount);
        pauseScreen();
        return createFD();
    }

    printDisplay("Enter the duration in months: ");
    int duration = getIntInput();

    // Minimum duration check
    if(duration < 6) {
        clearScreen();
        printError("Minimum FD duration is 6 months!\n");
        pauseScreen();
        return createFD();
    }

    printDisplay("Intrest Payable - M: Monthly/ Q: Quarterly/ O: On Maturity: ");
    char intrestPayable = getCharInput();

    int intrestRate = 0;
    if(intrestPayable == 'M' || intrestPayable == 'm'){
        intrestPayable = 'M';
        intrestRate = 7;
    }
    else if(intrestPayable == 'Q' || intrestPayable == 'q'){
        intrestPayable = 'Q';
        intrestRate = 10;
    }
    else if(intrestPayable == 'O' || intrestPayable == 'o'){
        intrestPayable = 'O';
        intrestRate = 15;
    }
    else {
        intrestPayable = 'M';
        intrestRate = 7;
    }

    // Ask if user wants to lock the FD
    printf(RED "\nDo you want to lock this FD? (Y/N): \n" RESET);
    char lockChoice = getCharInput();
    int lockStatus = 0;
    if(lockChoice == 'Y' || lockChoice == 'y') {
        lockStatus = 1;
    }

    int maturityAmount = CalculateFD(amount, duration, intrestPayable);

    printDisplay("Entered Details: \n");
    printDisplay("--------------------------------\n");

    printInfo("Amount: Rs. %d\n", amount);  
    printInfo("Duration: %d months\n", duration);

    if(intrestPayable == 'M'){
        printInfo("Intrest Payable: Monthly\n");
    }
    else if(intrestPayable == 'Q'){
        printInfo("Intrest Payable: Quarterly\n");
    }
    else if(intrestPayable == 'O'){
        printInfo("Intrest Payable: On Maturity\n");
    }

    printInfo("Interest Rate: %d%%\n", intrestRate);
    printInfo("Maturity Amount: Rs. %d\n", maturityAmount);
    printInfo("Lock Status: %s\n", lockStatus ? "Locked" : "Unlocked");
    printInfo("New Balance: Rs. %d\n", currentUser->balance - amount);

    printDisplay("--------------------------------\n");


    printDisplay("Do you want to proceed? (Y/N): ");
    char confirm = getCharInput();

    if(confirm == 'Y' || confirm == 'y' && fdCount < 100){

        clearScreen();

        if(fdCount < 100){
            // Deduct FD amount from balance
            currentUser->balance -= amount;
            
            saveFD(amount, duration, intrestPayable, intrestRate, maturityAmount, lockStatus);  //save FD Function
            fdCount++;  
            

        }

        loadingAnimation(3000);  
        clearScreen();
            
        printSuccess("FD Created Successfully!\n\n");
        printf("---------------------------\n");
        printInfo("FD Number: %d\n", fdCount);
        printInfo("Remaining Balance: Rs. %d\n", currentUser->balance);
        printf("---------------------------\n");
        
        pauseScreen();
        return FD_Menu();
    }
    else if(confirm == 'N' || confirm == 'n'){
        clearScreen();
        printError("FD Creation Cancelled!\n"); 
        pauseScreen();
        return FD_Menu();
    }
    else{
        clearScreen();
        printError("Invalid Input!\n");
        printError("FD Creation Failed.\n"); 
        pauseScreen();
        return FD_Menu();
    }
}



void viewFD(void) {

    clearScreen();
    enableColors();
    spinner(1000); // Use spinner for menu transition
    clearScreen();

    printWelcomeScreen("-----Apna Bank-----\n\n");
    printTitle("View FD\n\n");

    if(fdCount == 0){
        printWarning("No FDs created yet!\n");
        pauseScreen();
        return FD_Menu();
    }

    printInfo("Your FDs:\n");
    for(int i = 0; i < fdCount; i++){
        // Using i+1 for display to ensure 1-based numbering
        printf(BLUE "- FD No.: %02d | Amount: Rs. %d | Lock Status: %s |\n" RESET, i + 1, fd[i].amount, fd[i].Locked ? "Locked" : "Unlocked");
    }

    printDisplay("\nEnter FD Number to view details: ");
    int fdNumber = getIntInput();
    int fdIndex = fdNumber - 1;  // Convert to 0-based index

    if(fdIndex < 0 || fdIndex >= fdCount){
        clearScreen();
        printError("Invalid FD Number!\n");
        pauseScreen();
        return viewFD();
    }
    else if(fdIndex < fdCount){
        spinner(1000);  
        clearScreen();

        printWelcomeScreen("-----Apna Bank-----\n\n");
        printTitle("FD Details\n\n");
        
        printInfo("FD Number: %d\n", fdIndex + 1); // Display 1-based index
        printInfo("Amount: Rs. %d\n", fd[fdIndex].amount);
        printInfo("Duration: %d months\n", fd[fdIndex].duration);
        printInfo("Lock Status: %s\n", fd[fdIndex].Locked ? "Locked" : "Unlocked");
        
        if(fd[fdIndex].interestPayable == 'M'){
            printInfo("Interest Payable: Monthly\n");
        } else if(fd[fdIndex].interestPayable == 'Q'){
            printInfo("Interest Payable: Quarterly\n");
        } else if(fd[fdIndex].interestPayable == 'O'){
            printInfo("Interest Payable: On Maturity\n");
        }
        
        printInfo("Interest Rate: %d%%\n", fd[fdIndex].interestRate);
        printInfo("Maturity Amount: Rs. %d\n", fd[fdIndex].maturityAmount);
    }

else{
    clearScreen();
    printError("Invalid FD Number!\n");
    pauseScreen();
    return viewFD();
}

    pauseScreen();
    
    return FD_Menu();
}


void closeFD(void){
    clearScreen();
    enableColors();
    spinner(1000); 
    clearScreen();

    printWelcomeScreen("-----Apna Bank-----\n\n");
    printTitle("Close FD\n");

    if(fdCount == 0){
        printWarning("No FDs available to close!\n");
        pauseScreen();
        return FD_Menu();
    }

    // Show list of FDs first
    printInfo("Your FDs:\n");
    for(int i = 0; i < fdCount; i++){
        printf(BLUE "- FD No.: %02d | Amount: Rs. %d | Lock Status: %s\n" RESET, i + 1, fd[i].amount, fd[i].Locked ? "Locked" : "Unlocked"); // %02d means pad with 0s if digit < 2 for better alignment
    }

    printDisplay("\nEnter FD number to close: ");
    int fdNumber = getIntInput();
    int fdIndex = fdNumber - 1;  // Convert to 0-based index

    if(fdIndex < 0 || fdIndex >= fdCount){
        clearScreen();
        printError("Invalid FD Number!\n");
        pauseScreen();
        return FD_Menu();
    }

    else if (fd[fdIndex].Locked == 1){
        clearScreen();
        printError("FD is locked!\n");
        pauseScreen();
        return FD_Menu();
    }

        // Confirm deletion 
    printDisplay("\nAre you sure you want to close this FD? (Y/N): ");
    char confirm = getCharInput();

    if(confirm == 'Y' || confirm == 'y'){
        
        // Save the FD amount and maturity amount before deletion
        int closedFDAmount = fd[fdIndex].amount;
        int maturityAmt = fd[fdIndex].maturityAmount;

        // Shift all FDs after this one to the left (till -1)
        for(int i = fdIndex; i < fdCount - 1; i++){
            fd[i] = fd[i + 1];  // Copy next FD to current position
        }
        
        fdCount--;  // Decrease the count

        // Reorder FD numbers in structure
        for(int i = 0; i < fdCount; i++){
            fd[i].fdNumber = i; 
        }

        // Return maturity amount to user's balance
        currentUser->balance += maturityAmt;
        

        
        loadingAnimation(3000); 
        clearScreen();
        
        printSuccess("FD Closed Successfully!\n\n");
        printf("---------------------------\n");
        printInfo("Maturity Amount Credited: Rs. %d\n", maturityAmt);
        printInfo("FD Numbers have been reordered.\n");
        printInfo("New Balance: Rs. %d\n", currentUser->balance);
        printf("---------------------------\n");
    }
    else{
        clearScreen();
        printError("FD Closure Cancelled!\n"); 
    }

    pauseScreen();
    FD_Menu();
}



void saveFD(int amount, int duration, char intrestPayable, int intrestRate, int maturityAmount, int lockStatus){

    //save FD to structure
            fd[fdCount].fdNumber = fdCount;  
            fd[fdCount].amount = amount;
            fd[fdCount].duration = duration;
            fd[fdCount].interestPayable = intrestPayable; 
            fd[fdCount].interestRate = intrestRate;       
            fd[fdCount].maturityAmount = maturityAmount;
            fd[fdCount].Locked = lockStatus; // Save lock status

            strcpy(fd[fdCount].accountNumber, currentUser->accountNumber); 

}

int CalculateFD(int amount, int duration, char intrestPayable){
    int intrestRate = 0;
    
    if(intrestPayable == 'M' || intrestPayable == 'm'){
        intrestRate = 7;
    }
    else if(intrestPayable == 'Q' || intrestPayable == 'q'){
        intrestRate = 10;
    }
    else if(intrestPayable == 'O' || intrestPayable == 'o'){
        intrestRate = 15;
    }

    // Simple Interest Formula: SI = (P × R × T) / 100
    // Duration is in months, so we divide by 12 to convert to years
    
    int simpleInterest = (amount * intrestRate * duration) / (100 * 12);
    int maturityAmount = amount + simpleInterest;
    
    return maturityAmount;
}


void lockFD(int fdNumber){
    printDisplay("Do you want to lock the FD? (Y/N): ");
    char lock = getCharInput();

    if(lock == 'Y' || lock == 'y'){
        fd[fdNumber].Locked = 1;
        printSuccess("FD Locked Successfully!\n You can't withdraw the FD amount until it matures.");
        pauseScreen();
        return FD_Menu();
        }
    else if(lock == 'N' || lock == 'n'){
        printSuccess("FD Not Locked!\n");
        pauseScreen();
        return FD_Menu();
        }
    else{
        printError("Invalid Input!\n");
        pauseScreen();
        return FD_Menu();
        }
}
