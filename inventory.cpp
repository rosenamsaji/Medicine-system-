#include "common.h"
#include "inventory.h"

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
