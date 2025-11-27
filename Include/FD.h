#ifndef FD_H
#define FD_H

// Structure definition (must come before extern declarations)
struct FD_Details {
    char accountNumber[20];
    int amount;
    int duration;
    char interestPayable;   
    int interestRate;
    int maturityAmount;                                      
    int fdNumber;
    int Locked;
    int balance;
};

// Global variables (extern)
extern int fdCount;
extern struct FD_Details fd[100];
extern struct User *currentUser;

// Function declarations
void FD_Menu(void);
void createFD(void);
int CalculateFD(int amount, int duration, char intrestPayable);
void viewFD(void);
void closeFD(void);
void saveFD(int amount, int duration, char intrestPayable, int intrestRate, int maturityAmount, int lockStatus);
void lockFD(int fdNumber);

#endif