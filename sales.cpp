#include "common.h"
#include "sales.h"
#include "expiry.h"       /* uses isExpired() from Module 2 */
#include "substitute.h"   /* uses printApprovedAlternatives() from Module 3 */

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
