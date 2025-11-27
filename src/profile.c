#include <stdio.h>
#include "../include/profile.h"


void mask_account(int accno){
    printf("XXXX%d", accno % 1000);
}


void view_profile(int accno){
    struct user u;
    load_user(accno, &u);

    printf("\n--- USER PROFILE ---\n");
    printf("Account: "); mask_account(u.accno); printf("\n");
    printf("Name: %s\n", u.name);
    printf("Email: %s\n", u.email);
    printf("Occupation: %s\n", u.occupation);
    printf("PIN: ****\n");
}


void edit_profile(int accno){
    struct user u;
    load_user(accno, &u);

    printf("New Name: "); scanf("%s", u.name);
    printf("New Email: "); scanf("%s", u.email);
    printf("New Occupation: "); scanf("%s", u.occupation);


    save_user(u);
    printf("Profile updated successfully!\n");
}

