#include "common.h"
#include "substitute.h"
#include "expiry.h"      /* uses isExpired() from Module 2 */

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
