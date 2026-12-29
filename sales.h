/* sales.h - MODULE 4 : Stock and Sales Management (Member 4) */
#ifndef SALES_H
#define SALES_H

#include "common.h"

void lowStockAlert(const struct medicine *p);
void logSale(const struct medicine *p, int qty, float total);
void updateStock();
void recordSale();
void checkLowStock();
void calculateBill();
void generateSalesReport();
void module4Menu();

#endif
