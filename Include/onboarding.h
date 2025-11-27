#ifndef ONBOARDING_H
#define ONBOARDING_H

struct user {
int accno;
char name[50];
char email[50];
char occupation[50];
int pin;
};

int gen_acc();
void create_acc();
int login();
void save_user(struct user u);
int user_exists(int accno);
void load_user(int accno, struct user *u);


#endif