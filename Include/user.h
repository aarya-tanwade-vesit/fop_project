#ifndef USER_H
#define USER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 20
#define MAX_ACCOUNT_LEN 20

struct User {
    char name[MAX_NAME_LEN];
    char accountNumber[MAX_ACCOUNT_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    int balance;  // User's account balance
};

// Global variables for user management
extern struct User users[MAX_USERS];
extern int userCount;
extern struct User* currentUser;  // Currently logged in user (session)

// Function declarations
void loadUsersFromFile(const char* filename);
int login(const char* accountNumber);
void displayUserFDs(void);
int isLoggedIn(void);

#endif
