#include <stdio.h>
#include "../include/onboarding.h"
#include "../include/profile.h"
#include "../include/security.h"


void user_dashboard(int accno) {
    int choice;


    while (1) {
        printf("\n====== USER DASHBOARD ======\n");
        printf("1. View Profile\n");
        printf("2. Edit Profile\n");
        printf("3. Change PIN\n");
        printf("4. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);


        switch (choice) {
        case 1:
        view_profile(accno);
        break;
        case 2:
        edit_profile(accno);
        break;
        case 3:
        change_pin(accno);
        break;
        case 4:
        printf("Logged out successfully.\n");
        return;
        default:
        printf("Invalid option! Try again.\n");
        }
    }
}


int main() {
    int choice;


    while (1) {
        printf("\n========= WELCOME TO APNA BANK =========\n");
        printf("1. Register (Create Account)\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);


        switch (choice) {
        case 1:
        create_acc();
        break;

        case 2: {
        int accno = login();
        if (accno != -1) {
            user_dashboard(accno);
        }
        break;
        }
        case 3:
        printf("Thank you for using Apna Bank!\n");
        return 0;

        default:
        printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}