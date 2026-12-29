/* substitute.h - MODULE 3 : Medicine Substitute Finder (Member 3) */
#ifndef SUBSTITUTE_H
#define SUBSTITUTE_H

#include "common.h"

int  compareIngredients(const struct medicine *a, const struct medicine *b);
int  compareStrength(const struct medicine *a, const struct medicine *b);
int  compareForm(const struct medicine *a, const struct medicine *b);
int  isApproved(int a, int b);
void printAvailability(const struct medicine *p);
int  selectMedicine(struct medicine m[], int n);
void searchOriginalMedicine();
void searchSubstitute();
int  printApprovedAlternatives(struct medicine m[], int n, int idx);  /* used by Module 4 */
void compareMedicines();
void displayAlternatives();
void checkAvailability();
void approveSubstitute();
void module3Menu();

#endif
