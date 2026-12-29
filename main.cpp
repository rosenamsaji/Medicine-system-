#include "common.h"
#include "inventory.h"
#include "expiry.h"
#include "substitute.h"
#include "sales.h"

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
