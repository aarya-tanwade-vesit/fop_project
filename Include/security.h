#ifndef SECURITY_H
#define SECURITY_H

#include "onboarding.h"

int validate_pin(int accno);
void change_pin(int accno);
int track_invalid_attempts();
void lock_account();


#endif