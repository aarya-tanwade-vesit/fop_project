#include <stdio.h>
#include <string.h>
#include "../include/onboarding.h"
#include "../include/security.h"


int gen_acc() {
    FILE *fp = fopen("data/last_acc.txt", "r");
    int acc = 1000;

    if (fp) {
    fscanf(fp, "%d", &acc);
    fclose(fp);
    }

    fp = fopen("data/last_acc.txt", "w");
    fprintf(fp, "%d", acc + 1);
    fclose(fp);

    printf("Your Account Number: %d\n", acc);
    return acc;
}


int user_exists(int accno) {
    char file[100];
    sprintf(file, "data/users/%d.txt", accno);
    FILE *fp = fopen(file, "r");
    if(fp){ fclose(fp); return 1; }
    return 0;
}


void save_user(struct user u) {
    char file[100];
    sprintf(file, "data/users/%d.txt", u.accno);
    FILE *fp = fopen(file, "w");
    fprintf(fp, "%d|%s|%s|%s|%d", u.accno, u.name, u.email, u.occupation, u.pin);
    fclose(fp);
}


void load_user(int accno, struct user *u) {
    char file[100];
    sprintf(file, "data/users/%d.txt", accno);
    FILE *fp = fopen(file, "r");
    fscanf(fp, "%d|%[^|]|%[^|]|%[^|]|%d", &u->accno, u->name, u->email, u->occupation, &u->pin);
    fclose(fp);
}


void create_acc() {
    struct user u;
    int confirm, confpin;

    printf("Enter name: "); scanf("%s", u.name);
    printf("Enter email: "); scanf("%s", u.email);
    printf("Enter occupation: "); scanf("%s", u.occupation);

    do {
    printf("Set 4-digit PIN: "); scanf("%d", &u.pin);
    } while(u.pin < 1000 || u.pin > 9999);

    printf("Confirm PIN: "); scanf("%d", &confpin);
    if(u.pin != confpin){
        printf("PIN mismatch. Restart signup.\n");
        return;
    }

    u.accno = gen_acc();
    save_user(u);
    printf("Account created successfully!\n");
}


int login() {
    int accno;
    printf("Account Number: "); scanf("%d", &accno);

    if(!user_exists(accno)){
        printf("Account not found!\n");
        return -1;
    }

    if(validate_pin(accno)){
        printf("Login successful!\n");
        return accno;
    }

    printf("Login failed!\n");
    return -1;
}