/* ======================================================================
   common.cpp  -  SHARED BY ALL 4 MODULES (helper function definitions)
   ====================================================================== */
#include "common.h"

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
