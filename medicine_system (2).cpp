/* ======================================================================
   MEDICINE MANAGEMENT SYSTEM FOR A LOCAL MEDICAL SHOP  (C++ / Dev-C++)
   ----------------------------------------------------------------------
   PART 0 : COMMON SECTION   (shared by all 4 modules -> inventory.h)
   MODULE 1 : Medicine Inventory Management   (inventory.c)
   MODULE 2 : Medicine Expiry Alert System    (expiry.c)
   MODULE 3 : Medicine Substitute Finder      (substitute.c)
   MODULE 4 : Stock and Sales Management      (sales.c)
   MAIN     : Main menu that joins all four modules
   ====================================================================== */

/* ######################################################################
   #                    PART 0 : COMMON SECTION                         #
   #   (Every member must have this part. It is the shared header.)     #
   ###################################################################### */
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

/* ---------- input helpers (safe input, no scanf problems) ---------- */
void readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        exit(0);                              /* input closed -> quit */
    char *nl = strchr(buf, '\n');
    if (nl != NULL)
        *nl = '\0';
    else
    {
        int c;                                /* line too long: discard rest */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

void trim(char *s)
{
    int start = 0, end = (int)strlen(s) - 1;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) start++;
    while (end >= start && isspace((unsigned char)s[end])) end--;
    int i, j = 0;
    for (i = start; i <= end; i++) s[j++] = s[i];
    s[j] = '\0';
}

int readInt(const char *prompt, int minV, int maxV)
{
    char line[100], *endp;
    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        trim(line);
        if (line[0] != '\0')
        {
            long v = strtol(line, &endp, 10);
            if (*endp == '\0' && v >= minV && v <= maxV)
                return (int)v;
        }
        printf("  Invalid input. Enter a whole number from %d to %d.\n", minV, maxV);
    }
}

float readFloat(const char *prompt, float minV)
{
    char line[100], *endp;
    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        trim(line);
        if (line[0] != '\0')
        {
            double v = strtod(line, &endp);
            if (*endp == '\0' && v >= minV && v < 1000000.0)
                return (float)v;
        }
        printf("  Invalid input. Enter a number (minimum %.2f).\n", minV);
    }
}

void readText(const char *prompt, char *buf, int size)
{
    while (1)
    {
        printf("%s", prompt);
        readLine(buf, size);
        trim(buf);
        if (buf[0] != '\0')
        {
            for (int i = 0; buf[i] != '\0'; i++)
                if (buf[i] == '|') buf[i] = '-';   /* '|' is the file separator */
            return;
        }
        printf("  This field cannot be empty.\n");
    }
}

int readYesNo(const char *prompt)
{
    char line[50];
    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        trim(line);
        if (line[0] == 'y' || line[0] == 'Y') return 1;
        if (line[0] == 'n' || line[0] == 'N') return 0;
        printf("  Please type y or n.\n");
    }
}

/* ---------- date helpers (leap-year safe) ---------- */
int isLeap(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y)
{
    int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

int isValidDate(int d, int m, int y)
{
    if (y < 1900 || y > 2200) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > daysInMonth(m, y)) return 0;
    return 1;
}

/* number of days from 01/01/1900 -> lets us subtract two dates exactly */
long dateToDays(int d, int m, int y)
{
    long days = 0;
    for (int i = 1900; i < y; i++) days += isLeap(i) ? 366 : 365;
    for (int i = 1; i < m; i++)    days += daysInMonth(i, y);
    return days + d;
}

void getToday(int *d, int *m, int *y)
{
    time_t t = time(NULL);
    struct tm *lt = localtime(&t);
    *d = lt->tm_mday;
    *m = lt->tm_mon + 1;
    *y = lt->tm_year + 1900;
}

void readDate(const char *prompt, int *d, int *m, int *y)
{
    char line[100];
    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));
        trim(line);
        int a, b, c, n = 0;
        if (sscanf(line, "%d/%d/%d%n", &a, &b, &c, &n) == 3 &&
            line[n] == '\0' && isValidDate(a, b, c))
        {
            *d = a; *m = b; *y = c;
            return;
        }
        printf("  Invalid date. Use DD/MM/YYYY (example 10/01/2028).\n");
    }
}

/* ---------- text helpers ---------- */
int sameText(const char *a, const char *b)       /* equal, ignoring case */
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

int containsText(const char *hay, const char *needle)   /* ignoring case */
{
    int hl = (int)strlen(hay), nl = (int)strlen(needle);
    if (nl == 0) return 1;
    for (int i = 0; i + nl <= hl; i++)
    {
        int j = 0;
        while (j < nl && tolower((unsigned char)hay[i + j]) == tolower((unsigned char)needle[j])) j++;
        if (j == nl) return 1;
    }
    return 0;
}

/* ---------- inventory file read / write (used by every module) ---------- */
int loadMedicines(struct medicine m[])
{
    FILE *fp = fopen(INV_FILE, "r");
    int n = 0;
    if (fp == NULL) return 0;
    while (n < MAX &&
           fscanf(fp, "%d|%49[^|]|%19[^|]|%49[^|]|%19[^|]|%19[^|]|%d|%d|%d|%d|%d|%d|%d|%f ",
                  &m[n].id, m[n].name, m[n].batch, m[n].ingredient, m[n].strength, m[n].form,
                  &m[n].mfgDay, &m[n].mfgMonth, &m[n].mfgYear,
                  &m[n].expDay, &m[n].expMonth, &m[n].expYear,
                  &m[n].quantity, &m[n].price) == 14)
        n++;
    fclose(fp);
    return n;
}

void saveMedicines(struct medicine m[], int n)
{
    FILE *fp = fopen(INV_FILE, "w");
    if (fp == NULL)
    {
        printf("Error: cannot write to file %s\n", INV_FILE);
        return;
    }
    for (int i = 0; i < n; i++)
        fprintf(fp, "%d|%s|%s|%s|%s|%s|%d|%d|%d|%d|%d|%d|%d|%.2f\n",
                m[i].id, m[i].name, m[i].batch, m[i].ingredient, m[i].strength, m[i].form,
                m[i].mfgDay, m[i].mfgMonth, m[i].mfgYear,
                m[i].expDay, m[i].expMonth, m[i].expYear,
                m[i].quantity, m[i].price);
    fclose(fp);
}

int findIndexById(struct medicine m[], int n, int id)
{
    for (int i = 0; i < n; i++)
        if (m[i].id == id) return i;
    return -1;
}

void printFullDetails(const struct medicine *p)
{
    printf("  Medicine ID       : %d\n", p->id);
    printf("  Medicine Name     : %s\n", p->name);
    printf("  Batch Number      : %s\n", p->batch);
    printf("  Active Ingredient : %s\n", p->ingredient);
    printf("  Strength          : %s\n", p->strength);
    printf("  Dosage Form       : %s\n", p->form);
    printf("  Manufacturing Date: %02d/%02d/%04d\n", p->mfgDay, p->mfgMonth, p->mfgYear);
    printf("  Expiry Date       : %02d/%02d/%04d\n", p->expDay, p->expMonth, p->expYear);
    printf("  Quantity          : %d\n", p->quantity);
    printf("  Price             : Rs.%.2f\n", p->price);
}


/* convert a day-number (see dateToDays) back to DD/MM/YYYY */
void daysToDate(long n, int *d, int *m, int *y)
{
    int yr = 1900, mo = 1;
    while (n > (isLeap(yr) ? 366 : 365))
    {
        n -= isLeap(yr) ? 366 : 365;
        yr++;
    }
    while (n > daysInMonth(mo, yr))
    {
        n -= daysInMonth(mo, yr);
        mo++;
    }
    *d = (int)n;
    *m = mo;
    *y = yr;
}

/* shows the medicines so the user can pick an ID easily */
void showMedicineChoices(struct medicine m[], int n)
{
    printf("\nAvailable medicines (pick an ID):\n");
    for (int i = 0; i < n; i++)
        printf("  ID %-4d %-16.16s %-8.8s %-8.8s Stock: %d\n",
               m[i].id, m[i].name, m[i].strength, m[i].form, m[i].quantity);
}

/* ---------- sample data (so the system can be tried immediately) ---------- */
struct SampleMed
{
    int id;
    const char *name, *batch, *ingredient, *strength, *form;
    int mfgOffset, expOffset;          /* days from TODAY (negative = past) */
    int qty;
    float price;
};

static int pairInFile(int a, int b)
{
    FILE *fp = fopen(SUB_FILE, "r");
    int x, y;
    if (fp == NULL) return 0;
    while (fscanf(fp, "%d %d", &x, &y) == 2)
        if ((x == a && y == b) || (x == b && y == a))
        {
            fclose(fp);
            return 1;
        }
    fclose(fp);
    return 0;
}

/* Adds 5 sample medicines (skips IDs that already exist) and 2 approved
   substitute pairs. Returns how many medicines were added.
   Expiry dates are calculated from today's date, so the samples always
   show: safe / 30-day warning / expired / 90-day warning / low stock.   */
int loadSampleMedicines()
{
    static const SampleMed samples[] = {
        {101, "Paracetamol", "P123",  "Paracetamol",   "500mg", "Tablet", -300,  700, 100, 5.00f},
        {102, "Dolo 500",    "D500",  "Paracetamol",   "500mg", "Tablet", -300,   25,   0, 6.00f},
        {103, "Crocin 500",  "C500",  "Paracetamol",   "500mg", "Tablet", -740,  -15,  40, 5.50f},
        {104, "Cetirizine",  "Z10",   "Cetirizine",    "10mg",  "Tablet", -300,   75,   8, 3.00f},
        {105, "Vitamin C",   "VC500", "Ascorbic Acid", "500mg", "Tablet", -100,  200,  50, 2.00f}
    };
    struct medicine m[MAX];
    int n = loadMedicines(m), added = 0;
    int td, tmo, ty;
    getToday(&td, &tmo, &ty);
    long today = dateToDays(td, tmo, ty);

    for (int i = 0; i < 5 && n < MAX; i++)
    {
        if (findIndexById(m, n, samples[i].id) != -1) continue;
        struct medicine t;
        memset(&t, 0, sizeof(t));
        t.id = samples[i].id;
        strncpy(t.name, samples[i].name, sizeof(t.name) - 1);
        strncpy(t.batch, samples[i].batch, sizeof(t.batch) - 1);
        strncpy(t.ingredient, samples[i].ingredient, sizeof(t.ingredient) - 1);
        strncpy(t.strength, samples[i].strength, sizeof(t.strength) - 1);
        strncpy(t.form, samples[i].form, sizeof(t.form) - 1);
        daysToDate(today + samples[i].mfgOffset, &t.mfgDay, &t.mfgMonth, &t.mfgYear);
        daysToDate(today + samples[i].expOffset, &t.expDay, &t.expMonth, &t.expYear);
        t.quantity = samples[i].qty;
        t.price = samples[i].price;
        m[n++] = t;
        added++;
    }
    saveMedicines(m, n);

    /* pharmacist-approved substitutes: Dolo <-> Paracetamol, Dolo <-> Crocin */
    int pairs[2][2] = {{102, 101}, {102, 103}};
    for (int i = 0; i < 2; i++)
        if (!pairInFile(pairs[i][0], pairs[i][1]) &&
            findIndexById(m, n, pairs[i][0]) != -1 && findIndexById(m, n, pairs[i][1]) != -1)
        {
            FILE *fp = fopen(SUB_FILE, "a");
            if (fp != NULL)
            {
                fprintf(fp, "%d %d\n", pairs[i][0], pairs[i][1]);
                fclose(fp);
            }
        }
    return added;
}

/* ######################################################################
   #            MODULE 1 : MEDICINE INVENTORY MANAGEMENT                #
   #                       (Member 1 - inventory.c)                     #
   ###################################################################### */

void addMedicine()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n >= MAX)
    {
        printf("Inventory is full (%d medicines).\n", MAX);
        return;
    }

    struct medicine t;
    printf("\nEnter Medicine Details:\n");
    while (1)
    {
        t.id = readInt("  Medicine ID (number): ", 1, 999999);
        if (findIndexById(m, n, t.id) == -1) break;
        printf("  This ID already exists. Enter a unique ID.\n");
    }
    readText("  Medicine Name: ", t.name, sizeof(t.name));
    readText("  Batch Number: ", t.batch, sizeof(t.batch));
    readText("  Active Ingredient: ", t.ingredient, sizeof(t.ingredient));
    readText("  Strength (e.g. 500mg): ", t.strength, sizeof(t.strength));
    readText("  Dosage Form (tablet/capsule/syrup...): ", t.form, sizeof(t.form));
    readDate("  Manufacturing Date (DD/MM/YYYY): ", &t.mfgDay, &t.mfgMonth, &t.mfgYear);
    while (1)
    {
        readDate("  Expiry Date (DD/MM/YYYY): ", &t.expDay, &t.expMonth, &t.expYear);
        if (dateToDays(t.expDay, t.expMonth, t.expYear) > dateToDays(t.mfgDay, t.mfgMonth, t.mfgYear))
            break;
        printf("  Expiry date must be after the manufacturing date.\n");
    }
    t.quantity = readInt("  Quantity: ", 0, 1000000);
    t.price = readFloat("  Price (Rs.): ", 0.0f);

    m[n] = t;
    n++;
    saveMedicines(m, n);
    printf("\nMedicine added successfully!\n");
}

void displayMedicines()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    printf("\n%-5s %-20s %-10s %-12s %-8s %-9s\n", "ID", "NAME", "BATCH", "EXPIRY", "QTY", "PRICE");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-5d %-20.20s %-10.10s %02d/%02d/%04d   %-8d Rs.%-7.2f\n",
               m[i].id, m[i].name, m[i].batch,
               m[i].expDay, m[i].expMonth, m[i].expYear,
               m[i].quantity, m[i].price);
    printf("--------------------------------------------------------------------\n");
    printf("Total medicines: %d\n", n);
}

void searchMedicine()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    printf("\n1. Search by ID\n2. Search by Name\n");
    int ch = readInt("Enter choice: ", 1, 2);
    int found = 0;
    if (ch == 1)
    {
        int id = readInt("Enter Medicine ID: ", 1, 999999);
        int idx = findIndexById(m, n, id);
        if (idx != -1)
        {
            printf("\nMedicine found:\n");
            printFullDetails(&m[idx]);
            found = 1;
        }
    }
    else
    {
        char key[50];
        readText("Enter Medicine Name (full or part): ", key, sizeof(key));
        for (int i = 0; i < n; i++)
            if (containsText(m[i].name, key))
            {
                printf("\nMedicine found:\n");
                printFullDetails(&m[i]);
                found = 1;
            }
    }
    if (!found) printf("\nMedicine not found\n");
}

void updateMedicine()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int id = readInt("Enter Medicine ID to update: ", 1, 999999);
    int idx = findIndexById(m, n, id);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\nCurrent details:\n");
    printFullDetails(&m[idx]);

    printf("\nWhat do you want to update?\n");
    printf("1. Quantity\n2. Price\n3. Name\n4. Batch Number\n5. Active Ingredient\n");
    printf("6. Strength\n7. Dosage Form\n8. Manufacturing Date\n9. Expiry Date\n0. Cancel\n");
    int ch = readInt("Enter choice: ", 0, 9);
    struct medicine *p = &m[idx];
    switch (ch)
    {
        case 0: printf("Update cancelled.\n"); return;
        case 1: p->quantity = readInt("New Quantity: ", 0, 1000000); break;
        case 2: p->price = readFloat("New Price (Rs.): ", 0.0f); break;
        case 3: readText("New Name: ", p->name, sizeof(p->name)); break;
        case 4: readText("New Batch Number: ", p->batch, sizeof(p->batch)); break;
        case 5: readText("New Active Ingredient: ", p->ingredient, sizeof(p->ingredient)); break;
        case 6: readText("New Strength: ", p->strength, sizeof(p->strength)); break;
        case 7: readText("New Dosage Form: ", p->form, sizeof(p->form)); break;
        case 8:
            while (1)
            {
                int d, mo, y;
                readDate("New Manufacturing Date (DD/MM/YYYY): ", &d, &mo, &y);
                if (dateToDays(d, mo, y) < dateToDays(p->expDay, p->expMonth, p->expYear))
                {
                    p->mfgDay = d; p->mfgMonth = mo; p->mfgYear = y;
                    break;
                }
                printf("  Manufacturing date must be before the expiry date.\n");
            }
            break;
        case 9:
            while (1)
            {
                int d, mo, y;
                readDate("New Expiry Date (DD/MM/YYYY): ", &d, &mo, &y);
                if (dateToDays(d, mo, y) > dateToDays(p->mfgDay, p->mfgMonth, p->mfgYear))
                {
                    p->expDay = d; p->expMonth = mo; p->expYear = y;
                    break;
                }
                printf("  Expiry date must be after the manufacturing date.\n");
            }
            break;
    }
    saveMedicines(m, n);
    printf("\nMedicine updated successfully!\n");
}

void deleteMedicine()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int id = readInt("Enter Medicine ID to delete: ", 1, 999999);
    int idx = findIndexById(m, n, id);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\nMedicine to delete:\n");
    printFullDetails(&m[idx]);
    if (!readYesNo("\nAre you sure you want to delete this medicine? (y/n): "))
    {
        printf("Deletion cancelled.\n");
        return;
    }
    for (int i = idx; i < n - 1; i++)
        m[i] = m[i + 1];
    n--;
    saveMedicines(m, n);
    printf("Medicine deleted successfully!\n");
}

void module1Menu()
{
    int ch;
    do
    {
        printf("\n===== MEDICINE INVENTORY SYSTEM (MODULE 1) =====");
        printf("\n1. Add New Medicine");
        printf("\n2. Display All Medicines");
        printf("\n3. Search Medicine");
        printf("\n4. Update Medicine");
        printf("\n5. Delete Medicine");
        printf("\n6. Load Sample Medicines");
        printf("\n7. Exit / Back\n");
        ch = readInt("Select an option: ", 1, 7);
        switch (ch)
        {
            case 1: addMedicine(); break;
            case 2: displayMedicines(); break;
            case 3: searchMedicine(); break;
            case 4: updateMedicine(); break;
            case 5: deleteMedicine(); break;
            case 6:
            {
                int c = loadSampleMedicines();
                if (c > 0) printf("\n%d sample medicine(s) loaded.\n", c);
                else       printf("\nSample medicines are already in the inventory.\n");
                break;
            }
        }
    } while (ch != 7);
}


/* ######################################################################
   #              MODULE 2 : MEDICINE EXPIRY ALERT SYSTEM               #
   #                       (Member 2 - expiry.c)                        #
   ###################################################################### */

/* Days left until expiry (negative = already expired).
   The expiry date itself is the last valid day. */
int calculateDaysLeft(const struct medicine *p)
{
    int d, mo, y;
    getToday(&d, &mo, &y);
    return (int)(dateToDays(p->expDay, p->expMonth, p->expYear) - dateToDays(d, mo, y));
}

int isExpired(const struct medicine *p)      /* also used by Module 3 and 4 */
{
    return calculateDaysLeft(p) < 0;
}

/* alert level: -1 expired, 30 / 60 / 90 = warning level, 0 = safe */
int getExpiryLevel(int daysLeft)
{
    if (daysLeft < 0)   return -1;
    if (daysLeft <= 30) return 30;
    if (daysLeft <= 60) return 60;
    if (daysLeft <= 90) return 90;
    return 0;
}

void checkExpiry()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    int d, mo, y;
    getToday(&d, &mo, &y);
    printf("\nMEDICINE EXPIRY MONITOR   (Today: %02d/%02d/%04d)\n", d, mo, y);
    printf("%-5s %-18s %-10s %-12s %s\n", "ID", "NAME", "BATCH", "EXPIRY", "STATUS");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        int days = calculateDaysLeft(&m[i]);
        int lvl = getExpiryLevel(days);
        printf("%-5d %-18.18s %-10.10s %02d/%02d/%04d   ",
               m[i].id, m[i].name, m[i].batch, m[i].expDay, m[i].expMonth, m[i].expYear);
        if (lvl == -1)      printf("EXPIRED (%d days ago) - NOT FOR SALE\n", -days);
        else if (lvl == 30) printf("%d days left - EXPIRING SOON (30-day warning)\n", days);
        else if (lvl == 60) printf("%d days left - 60-day warning\n", days);
        else if (lvl == 90) printf("%d days left - 90-day warning\n", days);
        else                printf("%d days left - NOT IN ALERT PERIOD\n", days);
    }
}

void displayExpired()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    int count = 0;
    printf("\n===== EXPIRED MEDICINES =====\n");
    for (int i = 0; i < n; i++)
        if (isExpired(&m[i]))
        {
            printf("Name: %s | Batch: %s | Expiry: %02d/%02d/%04d\n",
                   m[i].name, m[i].batch, m[i].expDay, m[i].expMonth, m[i].expYear);
            printf("   Status: EXPIRED - UNAVAILABLE FOR SALE\n");
            count++;
        }
    if (count == 0) printf("No expired medicines found.\n");
    else            printf("\nTotal expired medicines: %d\n", count);
}

void displayExpiringSoon()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    int found = 0;
    int bands[3][2] = {{0, 30}, {31, 60}, {61, 90}};
    const char *titles[3] = {"EXPIRING WITHIN 30 DAYS", "EXPIRING WITHIN 31-60 DAYS", "EXPIRING WITHIN 61-90 DAYS"};
    for (int b = 0; b < 3; b++)
    {
        int c = 0;
        printf("\n--- %s ---\n", titles[b]);
        for (int i = 0; i < n; i++)
        {
            int days = calculateDaysLeft(&m[i]);
            if (days >= bands[b][0] && days <= bands[b][1])
            {
                printf("Name: %s | Batch: %s | Expiry: %02d/%02d/%04d | %d days remaining\n",
                       m[i].name, m[i].batch, m[i].expDay, m[i].expMonth, m[i].expYear, days);
                c++;
                found++;
            }
        }
        if (c == 0) printf("None.\n");
    }
    if (found == 0) printf("\nNo medicines are nearing expiry.\n");
}

void showDaysLeft()                         /* menu option 4 */
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int id = readInt("Enter Medicine ID: ", 1, 999999);
    int idx = findIndexById(m, n, id);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    int days = calculateDaysLeft(&m[idx]);
    int lvl = getExpiryLevel(days);
    printf("\nMedicine: %s (Batch %s)\n", m[idx].name, m[idx].batch);
    printf("Expiry date: %02d/%02d/%04d\n", m[idx].expDay, m[idx].expMonth, m[idx].expYear);
    if (lvl == -1)
        printf("WARNING: EXPIRED %d day(s) ago. Do NOT sell this medicine.\n", -days);
    else
    {
        printf("%d day(s) remaining\n", days);
        if (lvl == 30)      printf("WARNING: Expires within 30 days!\n");
        else if (lvl == 60) printf("WARNING: Expires within 60 days.\n");
        else if (lvl == 90) printf("NOTICE: Expires within 90 days.\n");
        else                printf("NOT IN ALERT PERIOD\n");
    }
}

void generateExpiryReport()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    int expired = 0, w30 = 0, w60 = 0, w90 = 0;
    for (int i = 0; i < n; i++)
    {
        int lvl = getExpiryLevel(calculateDaysLeft(&m[i]));
        if (lvl == -1) expired++;
        else if (lvl == 30) w30++;
        else if (lvl == 60) w60++;
        else if (lvl == 90) w90++;
    }
    int d, mo, y;
    getToday(&d, &mo, &y);
    printf("\n========== EXPIRY REPORT (%02d/%02d/%04d) ==========\n", d, mo, y);
    printf("Total medicines in inventory        : %d\n", n);
    printf("Expired medicines                   : %d\n", expired);
    printf("Expiring within 30 days             : %d\n", w30);
    printf("Expiring within 31-60 days          : %d\n", w60);
    printf("Expiring within 61-90 days          : %d\n", w90);
    printf("Total nearing expiry (within 90 days): %d\n", w30 + w60 + w90);
    printf("\nMedicines requiring attention:\n");
    int any = 0;
    for (int i = 0; i < n; i++)
    {
        int days = calculateDaysLeft(&m[i]);
        int lvl = getExpiryLevel(days);
        if (lvl != 0)
        {
            if (lvl == -1)
                printf("  [EXPIRED]  %s (Batch %s) - expired on %02d/%02d/%04d\n",
                       m[i].name, m[i].batch, m[i].expDay, m[i].expMonth, m[i].expYear);
            else
                printf("  [%d-DAY]   %s (Batch %s) - %d days left\n", lvl, m[i].name, m[i].batch, days);
            any = 1;
        }
    }
    if (!any) printf("  None. All medicines are safe.\n");
}

void module2Menu()
{
    int ch;
    do
    {
        printf("\n===== EXPIRY ALERT SYSTEM (MODULE 2) =====");
        printf("\n1. Check Medicine Expiry");
        printf("\n2. Display Expired Medicines");
        printf("\n3. Display Expiring Soon");
        printf("\n4. Calculate Days Left");
        printf("\n5. Generate Expiry Report");
        printf("\n6. Exit / Back\n");
        ch = readInt("Select an option: ", 1, 6);
        switch (ch)
        {
            case 1: checkExpiry(); break;
            case 2: displayExpired(); break;
            case 3: displayExpiringSoon(); break;
            case 4: showDaysLeft(); break;
            case 5: generateExpiryReport(); break;
        }
    } while (ch != 6);
}


/* ######################################################################
   #              MODULE 3 : MEDICINE SUBSTITUTE FINDER                 #
   #                       (Member 3 - substitute.c)                    #
   ###################################################################### */
/* Approved substitute pairs are kept in a SEPARATE file (substitutes.txt),
   one pair per line:  medicineID  substituteID                          */

int compareIngredients(const struct medicine *a, const struct medicine *b)
{
    return sameText(a->ingredient, b->ingredient);
}

int compareStrength(const struct medicine *a, const struct medicine *b)
{
    return sameText(a->strength, b->strength);
}

int compareForm(const struct medicine *a, const struct medicine *b)
{
    return sameText(a->form, b->form);
}

int isApproved(int a, int b)       /* has a pharmacist approved this pair? */
{
    FILE *fp = fopen(SUB_FILE, "r");
    int x, y;
    if (fp == NULL) return 0;
    while (fscanf(fp, "%d %d", &x, &y) == 2)
        if ((x == a && y == b) || (x == b && y == a))
        {
            fclose(fp);
            return 1;
        }
    fclose(fp);
    return 0;
}

void printAvailability(const struct medicine *p)
{
    if (isExpired(p))         printf("EXPIRED - not available for sale");
    else if (p->quantity > 0) printf("In stock: %d", p->quantity);
    else                      printf("OUT OF STOCK");
}

/* ask for ID or name and return the index of the chosen medicine (or -1) */
int selectMedicine(struct medicine m[], int n)
{
    showMedicineChoices(m, n);
    printf("\n1. Enter Medicine ID\n2. Enter Medicine Name\n");
    int ch = readInt("Enter choice: ", 1, 2);
    if (ch == 1)
    {
        int id = readInt("Medicine ID: ", 1, 999999);
        return findIndexById(m, n, id);
    }
    char key[50];
    int matches[MAX], c = 0;
    readText("Medicine Name (full or part): ", key, sizeof(key));
    for (int i = 0; i < n; i++)
        if (containsText(m[i].name, key))
            matches[c++] = i;
    if (c == 0) return -1;
    if (c == 1) return matches[0];
    printf("Several medicines match:\n");
    for (int i = 0; i < c; i++)
        printf("  ID %d - %s (%s, %s)\n", m[matches[i]].id, m[matches[i]].name,
               m[matches[i]].strength, m[matches[i]].form);
    int id = readInt("Enter the ID of the medicine you want: ", 1, 999999);
    return findIndexById(m, n, id);
}

/* Menu 1 : Search Medicine */
void searchOriginalMedicine()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    int idx = selectMedicine(m, n);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\nMedicine details:\n");
    printFullDetails(&m[idx]);
    printf("  Availability      : ");
    printAvailability(&m[idx]);
    printf("\n");
}

/* Menu 2 : Find Substitutes (all medicines with same ingredient + strength) */
void searchSubstitute()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    int idx = selectMedicine(m, n);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\nOriginal medicine: %s | Ingredient: %s | Strength: %s | Form: %s\n",
           m[idx].name, m[idx].ingredient, m[idx].strength, m[idx].form);
    printf("Availability: ");
    printAvailability(&m[idx]);
    printf("\n\nMedicines with the same active ingredient and strength:\n");
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (i == idx) continue;
        if (compareIngredients(&m[idx], &m[i]) && compareStrength(&m[idx], &m[i]))
        {
            printf("\n  ID %d - %s (Form: %s, Price: Rs.%.2f)\n", m[i].id, m[i].name, m[i].form, m[i].price);
            if (isApproved(m[idx].id, m[i].id))
                printf("    Pharmacist status: APPROVED SUBSTITUTE\n");
            else
                printf("    Pharmacist status: NOT APPROVED - do not offer until a pharmacist verifies\n");
            if (!compareForm(&m[idx], &m[i]))
                printf("    NOTE: Dosage form is different (%s vs %s)\n", m[idx].form, m[i].form);
            printf("    Availability: ");
            printAvailability(&m[i]);
            printf("\n");
            found = 1;
        }
    }
    if (!found) printf("  None found.\n");
}

/* Prints verified, non-expired alternatives. Returns how many can be sold now. */
int printApprovedAlternatives(struct medicine m[], int n, int idx)
{
    int shown = 0, available = 0;
    for (int i = 0; i < n; i++)
    {
        if (i == idx) continue;
        if (!isApproved(m[idx].id, m[i].id)) continue;
        if (!compareIngredients(&m[idx], &m[i]) || !compareStrength(&m[idx], &m[i])) continue;
        if (isExpired(&m[i])) continue;              /* never show expired stock */
        printf("\n  %s (ID %d)\n", m[i].name, m[i].id);
        printf("    Active ingredient: %s | Strength: %s | Form: %s\n", m[i].ingredient, m[i].strength, m[i].form);
        printf("    Price: Rs.%.2f\n", m[i].price);
        printf("    Availability: ");
        printAvailability(&m[i]);
        printf("\n");
        shown++;
        if (m[i].quantity > 0) available++;
    }
    if (shown == 0)
        printf("\n  No verified substitute is available.\n");
    else if (available == 0)
        printf("\n  All verified substitutes are currently out of stock.\n");
    return available;
}

/* Menu 3 : Compare Medicines */
void compareMedicines()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n < 2)
    {
        printf("\nAt least two medicines are needed in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int a = findIndexById(m, n, readInt("Enter ID of the ORIGINAL medicine: ", 1, 999999));
    int b = findIndexById(m, n, readInt("Enter ID of the ALTERNATIVE medicine: ", 1, 999999));
    if (a == -1 || b == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\n%-20s %-22s %-22s\n", "", "ORIGINAL", "ALTERNATIVE");
    printf("%-20s %-22.22s %-22.22s\n", "Name", m[a].name, m[b].name);
    printf("%-20s %-22.22s %-22.22s\n", "Active ingredient", m[a].ingredient, m[b].ingredient);
    printf("%-20s %-22.22s %-22.22s\n", "Strength", m[a].strength, m[b].strength);
    printf("%-20s %-22.22s %-22.22s\n", "Dosage form", m[a].form, m[b].form);
    printf("%-20s Rs.%-19.2f Rs.%-19.2f\n", "Price", m[a].price, m[b].price);
    printf("\nSame ingredient : %s\n", compareIngredients(&m[a], &m[b]) ? "YES" : "NO");
    printf("Same strength   : %s\n", compareStrength(&m[a], &m[b]) ? "YES" : "NO");
    printf("Same form       : %s\n", compareForm(&m[a], &m[b]) ? "YES" : "NO");
    printf("Pharmacist approved: %s\n", isApproved(m[a].id, m[b].id) ? "YES" : "NO");
    printf("\nNOTE: A pharmacist must verify suitability before any substitution.\n");
}

/* Menu 4 : Display Available (verified) Substitutes */
void displayAlternatives()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    int idx = selectMedicine(m, n);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\nVerified alternatives for %s (%s, %s):\n", m[idx].name, m[idx].ingredient, m[idx].strength);
    printApprovedAlternatives(m, n, idx);
}

/* Menu 5 : Check Availability */
void checkAvailability()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    int idx = selectMedicine(m, n);
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\n%s (ID %d): ", m[idx].name, m[idx].id);
    printAvailability(&m[idx]);
    printf("\n");
}

/* Menu 6 : pharmacist approves a substitute pair */
void approveSubstitute()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n < 2)
    {
        printf("\nAt least two medicines are needed in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int a = findIndexById(m, n, readInt("Enter ID of the ORIGINAL medicine: ", 1, 999999));
    int b = findIndexById(m, n, readInt("Enter ID of the SUBSTITUTE medicine: ", 1, 999999));
    if (a == -1 || b == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    if (a == b)
    {
        printf("\nA medicine cannot be its own substitute.\n");
        return;
    }
    if (!compareIngredients(&m[a], &m[b]) || !compareStrength(&m[a], &m[b]))
    {
        printf("\nCannot approve: active ingredient and strength must match.\n");
        return;
    }
    if (isApproved(m[a].id, m[b].id))
    {
        printf("\nThis pair is already approved.\n");
        return;
    }
    if (!compareForm(&m[a], &m[b]))
        printf("NOTE: dosage forms differ (%s vs %s).\n", m[a].form, m[b].form);
    if (!readYesNo("Has a pharmacist verified this substitute? (y/n): "))
    {
        printf("Not approved.\n");
        return;
    }
    FILE *fp = fopen(SUB_FILE, "a");
    if (fp == NULL)
    {
        printf("Error: cannot write to file %s\n", SUB_FILE);
        return;
    }
    fprintf(fp, "%d %d\n", m[a].id, m[b].id);
    fclose(fp);
    printf("Substitute pair approved and saved.\n");
}

void module3Menu()
{
    int ch;
    do
    {
        printf("\n===== SUBSTITUTE FINDER (MODULE 3) =====");
        printf("\n1. Search Medicine");
        printf("\n2. Find Substitutes");
        printf("\n3. Compare Medicines");
        printf("\n4. Display Alternatives (verified only)");
        printf("\n5. Check Availability");
        printf("\n6. Approve a Substitute (pharmacist)");
        printf("\n7. Exit / Back\n");
        ch = readInt("Select an option: ", 1, 7);
        switch (ch)
        {
            case 1: searchOriginalMedicine(); break;
            case 2: searchSubstitute(); break;
            case 3: compareMedicines(); break;
            case 4: displayAlternatives(); break;
            case 5: checkAvailability(); break;
            case 6: approveSubstitute(); break;
        }
    } while (ch != 7);
}


/* ######################################################################
   #              MODULE 4 : STOCK AND SALES MANAGEMENT                 #
   #                       (Member 4 - sales.c)                         #
   ###################################################################### */
/* Each sale is saved in sales.txt as:
   id|name|quantity|unitPrice|total|day|month|year                       */

void lowStockAlert(const struct medicine *p)
{
    if (p->quantity < LOW_STOCK_LIMIT)
        printf("  *** LOW STOCK ALERT: %s has only %d left. Please consider restocking. ***\n",
               p->name, p->quantity);
}

void logSale(const struct medicine *p, int qty, float total)
{
    FILE *fp = fopen(SALES_FILE, "a");
    int d, mo, y;
    if (fp == NULL)
    {
        printf("Warning: could not save the sale record.\n");
        return;
    }
    getToday(&d, &mo, &y);
    fprintf(fp, "%d|%s|%d|%.2f|%.2f|%d|%d|%d\n", p->id, p->name, qty, p->price, total, d, mo, y);
    fclose(fp);
}

/* Menu 1 : Update Stock (stock arrival / manual reduction) */
void updateStock()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int idx = findIndexById(m, n, readInt("Enter Medicine ID: ", 1, 999999));
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    printf("\n%s - current stock: %d\n", m[idx].name, m[idx].quantity);
    printf("1. Add stock (new stock arrived)\n2. Reduce stock (damaged / returned / correction)\n");
    int ch = readInt("Enter choice: ", 1, 2);
    if (ch == 1)
    {
        int q = readInt("Quantity to add: ", 1, 1000000);
        m[idx].quantity += q;
    }
    else
    {
        int q = readInt("Quantity to reduce: ", 1, 1000000);
        if (q > m[idx].quantity)
        {
            printf("Cannot reduce by %d. Only %d in stock (stock cannot be negative).\n", q, m[idx].quantity);
            return;
        }
        m[idx].quantity -= q;
    }
    saveMedicines(m, n);
    printf("Stock updated. New quantity of %s: %d\n", m[idx].name, m[idx].quantity);
    lowStockAlert(&m[idx]);
}

/* Menu 2 : Record Medicine Sale (can sell several medicines in one bill) */
void recordSale()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    char names[20][50];
    int qtys[20];
    float prices[20], totals[20];
    int items = 0;
    float grand = 0;

    do
    {
        int idx = findIndexById(m, n, readInt("\nEnter Medicine ID: ", 1, 999999));
        if (idx == -1)
        {
            printf("Medicine not found\n");
        }
        else if (isExpired(&m[idx]))
        {
            printf("SALE BLOCKED: %s (Batch %s) is EXPIRED and cannot be sold.\n", m[idx].name, m[idx].batch);
        }
        else if (m[idx].quantity == 0)
        {
            printf("%s is OUT OF STOCK.\n", m[idx].name);
            printf("Verified substitutes (Module 3):");
            printApprovedAlternatives(m, n, idx);
        }
        else
        {
            printf("%s | Price: Rs.%.2f | Available: %d\n", m[idx].name, m[idx].price, m[idx].quantity);
            int q = readInt("Enter quantity purchased: ", 1, 1000000);
            if (q > m[idx].quantity)
            {
                printf("Insufficient stock. Only %d available.\n", m[idx].quantity);
            }
            else
            {
                float total = q * m[idx].price;
                int prev = m[idx].quantity;
                m[idx].quantity -= q;                     /* reduce stock */
                saveMedicines(m, n);
                logSale(&m[idx], q, total);               /* save sale record */
                printf("Sale recorded. Previous stock: %d | Sold: %d | Remaining: %d\n",
                       prev, q, m[idx].quantity);
                lowStockAlert(&m[idx]);
                if (items < 20)
                {
                    strcpy(names[items], m[idx].name);
                    qtys[items] = q;
                    prices[items] = m[idx].price;
                    totals[items] = total;
                    grand += total;
                    items++;
                }
            }
        }
    } while (readYesNo("\nAdd another medicine to this sale? (y/n): "));

    if (items > 0)
    {
        printf("\n=========== BILL ===========\n");
        printf("%-18s %-5s %-9s %-9s\n", "Medicine", "Qty", "Price", "Amount");
        for (int i = 0; i < items; i++)
            printf("%-18.18s %-5d %-9.2f %-9.2f\n", names[i], qtys[i], prices[i], totals[i]);
        printf("----------------------------\n");
        printf("TOTAL BILL: Rs.%.2f\n", grand);
    }
}

/* Menu 3 : Check Low Stock */
void checkLowStock()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    int count = 0;
    printf("\n===== LOW STOCK (below %d) =====\n", LOW_STOCK_LIMIT);
    for (int i = 0; i < n; i++)
        if (m[i].quantity < LOW_STOCK_LIMIT)
        {
            printf("ID %d - %s : only %d remaining\n", m[i].id, m[i].name, m[i].quantity);
            count++;
        }
    if (count == 0) printf("No medicines are low on stock.\n");
    else            printf("\n%d medicine(s) need restocking.\n", count);
}

/* Menu 4 : Calculate Bill (does NOT change stock) */
void calculateBill()
{
    struct medicine m[MAX];
    int n = loadMedicines(m);
    if (n == 0)
    {
        printf("\nNo medicines available in the inventory.\n");
        return;
    }
    showMedicineChoices(m, n);
    int idx = findIndexById(m, n, readInt("Enter Medicine ID: ", 1, 999999));
    if (idx == -1)
    {
        printf("\nMedicine not found\n");
        return;
    }
    int q = readInt("Enter purchase quantity: ", 1, 1000000);
    printf("\n=========== BILL ===========\n");
    printf("Medicine      : %s\n", m[idx].name);
    printf("Price per unit: Rs.%.2f\n", m[idx].price);
    printf("Quantity      : %d\n", q);
    printf("TOTAL BILL    : Rs.%.2f\n", q * m[idx].price);
    if (isExpired(&m[idx]))
        printf("WARNING: This medicine is EXPIRED and cannot be sold.\n");
    else if (q > m[idx].quantity)
        printf("WARNING: Only %d in stock - this sale is not possible.\n", m[idx].quantity);
}

/* Menu 5 : Generate Sales Report */
void generateSalesReport()
{
    FILE *fp = fopen(SALES_FILE, "r");
    if (fp == NULL)
    {
        printf("\nNo sales recorded yet.\n");
        return;
    }
    int ids[500], qty[500], count = 0;
    char names[500][50];
    float revenue[500];
    float grandTotal = 0;
    int id, q, d, mo, y;
    char name[50];
    float price, total;
    while (fscanf(fp, "%d|%49[^|]|%d|%f|%f|%d|%d|%d ", &id, name, &q, &price, &total, &d, &mo, &y) == 8)
    {
        int k = -1;
        for (int i = 0; i < count; i++)
            if (ids[i] == id) { k = i; break; }
        if (k == -1 && count < 500)
        {
            k = count++;
            ids[k] = id;
            strcpy(names[k], name);
            qty[k] = 0;
            revenue[k] = 0;
        }
        if (k != -1)
        {
            qty[k] += q;
            revenue[k] += total;
            grandTotal += total;
        }
    }
    fclose(fp);
    if (count == 0)
    {
        printf("\nNo sales recorded yet.\n");
        return;
    }
    printf("\n=========== SALES REPORT ===========\n");
    printf("%-5s %-20s %-10s %-12s\n", "ID", "MEDICINE", "QTY SOLD", "REVENUE");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++)
        printf("%-5d %-20.20s %-10d Rs.%-10.2f\n", ids[i], names[i], qty[i], revenue[i]);
    printf("--------------------------------------------------\n");
    printf("TOTAL SALES REVENUE: Rs.%.2f\n", grandTotal);
}

void module4Menu()
{
    int ch;
    do
    {
        printf("\n===== STOCK AND SALES MANAGEMENT (MODULE 4) =====");
        printf("\n1. Update Stock");
        printf("\n2. Record Medicine Sale");
        printf("\n3. Check Low Stock");
        printf("\n4. Calculate Bill");
        printf("\n5. Generate Sales Report");
        printf("\n6. Exit / Back\n");
        ch = readInt("Select an option: ", 1, 6);
        switch (ch)
        {
            case 1: updateStock(); break;
            case 2: recordSale(); break;
            case 3: checkLowStock(); break;
            case 4: calculateBill(); break;
            case 5: generateSalesReport(); break;
        }
    } while (ch != 6);
}


/* ######################################################################
   #                     MAIN : JOINS ALL 4 MODULES                     #
   ###################################################################### */
int main()
{
    int ch;
    struct medicine tmp[MAX];
    if (loadMedicines(tmp) == 0)
    {
        loadSampleMedicines();
        printf("\nInventory was empty - 5 sample medicines were loaded so you can try the system.\n");
    }
    do
    {
        printf("\n==========================================");
        printf("\n     MEDICAL SHOP MANAGEMENT SYSTEM");
        printf("\n==========================================");
        printf("\n1. Medicine Inventory Management  (Module 1)");
        printf("\n2. Medicine Expiry Alert System   (Module 2)");
        printf("\n3. Medicine Substitute Finder     (Module 3)");
        printf("\n4. Stock and Sales Management     (Module 4)");
        printf("\n5. Exit\n");
        ch = readInt("Select a module: ", 1, 5);
        switch (ch)
        {
            case 1: module1Menu(); break;
            case 2: module2Menu(); break;
            case 3: module3Menu(); break;
            case 4: module4Menu(); break;
        }
    } while (ch != 5);
    printf("\nThank you. Goodbye!\n");
    return 0;
}
