/* ======================================================================
   common.h  -  SHARED BY ALL 4 MODULES (structure, constants, helpers)
   Every team member needs common.h and common.cpp.
   ====================================================================== */
#ifndef COMMON_H
#define COMMON_H

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

#define MAX 100                      /* maximum medicines                */
#define INV_FILE   "medicines.txt"   /* written by Module 1              */
#define SUB_FILE   "substitutes.txt" /* written by Module 3              */
#define SALES_FILE "sales.txt"       /* written by Module 4              */
#define LOW_STOCK_LIMIT 10           /* below this quantity = low stock  */

/* ONE structure shared by all modules, so all records are compatible */
struct medicine
{
    int   id;
    char  name[50];
    char  batch[20];
    char  ingredient[50];
    char  strength[20];
    char  form[20];
    int   mfgDay, mfgMonth, mfgYear;
    int   expDay, expMonth, expYear;
    int   quantity;
    float price;
};

/* input helpers */
void  readLine(char *buf, int size);
void  trim(char *s);
int   readInt(const char *prompt, int minV, int maxV);
float readFloat(const char *prompt, float minV);
void  readText(const char *prompt, char *buf, int size);
int   readYesNo(const char *prompt);

/* date helpers */
int   isLeap(int y);
int   daysInMonth(int m, int y);
int   isValidDate(int d, int m, int y);
long  dateToDays(int d, int m, int y);
void  daysToDate(long n, int *d, int *m, int *y);
void  getToday(int *d, int *m, int *y);
void  readDate(const char *prompt, int *d, int *m, int *y);

/* text helpers */
int   sameText(const char *a, const char *b);
int   containsText(const char *hay, const char *needle);

/* inventory file helpers (used by every module) */
int   loadMedicines(struct medicine m[]);
void  saveMedicines(struct medicine m[], int n);
int   findIndexById(struct medicine m[], int n, int id);
void  printFullDetails(const struct medicine *p);
void  showMedicineChoices(struct medicine m[], int n);

/* sample data */
int   loadSampleMedicines();

#endif
