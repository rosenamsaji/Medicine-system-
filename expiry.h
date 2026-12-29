/* expiry.h - MODULE 2 : Medicine Expiry Alert System (Member 2) */
#ifndef EXPIRY_H
#define EXPIRY_H

#include "common.h"

int  calculateDaysLeft(const struct medicine *p);
int  isExpired(const struct medicine *p);      /* used by Module 3 and 4 */
int  getExpiryLevel(int daysLeft);
void checkExpiry();
void displayExpired();
void displayExpiringSoon();
void showDaysLeft();
void generateExpiryReport();
void module2Menu();

#endif
