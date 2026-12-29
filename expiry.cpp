#include "common.h"
#include "expiry.h"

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
