#include <stdio.h>
#include "../include/security.h"


int track_invalid_attempts(){
    static int attempts = 0;
    return ++attempts;
}


void lock_account(){
    printf("Account locked due to multiple failed attempts.\n");
}


int validate_pin(int accno){
    struct user u;
    int pin;
    load_user(accno, &u);

    for(int i = 0; i < 3; i++){
        printf("Enter PIN: "); scanf("%d", &pin);
        if(pin == u.pin) return 1;
        if(track_invalid_attempts() >= 3){ lock_account(); return 0; }
        printf("Incorrect PIN!\n");
    }
    return 0;
}


void change_pin(int accno){
    struct user u;
    int newpin, conf;

    load_user(accno, &u);

    printf("New PIN: "); scanf("%d", &newpin);
    printf("Confirm PIN: "); scanf("%d", &conf);

    if(newpin == conf && newpin >= 1000 && newpin <= 9999){
        u.pin = newpin;
        save_user(u);
        printf("PIN updated successfully!\n");
    }
    else {
        printf("Invalid PIN or mismatch!\n");
    }
}