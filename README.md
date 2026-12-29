# Medicine-system-
A modular C console application for pharmacy and medicine management, split into four core modules—Inventory, Expiry, Substitute, and Sales—built collaboratively for structured stock tracking and billing.
MEDICAL SHOP MANAGEMENT SYSTEM  (C++)
=====================================

FILES AND OWNERS
----------------
Shared by everyone (keep these in every copy of the project)
  common.h / common.cpp    structure, input helpers, date helpers, file helpers, sample data

Member 1 - Module 1 : Medicine Inventory Management
  inventory.h / inventory.cpp

Member 2 - Module 2 : Medicine Expiry Alert System
  expiry.h / expiry.cpp

Member 3 - Module 3 : Medicine Substitute Finder
  substitute.h / substitute.cpp      (also needs expiry.h / expiry.cpp)

Member 4 - Module 4 : Stock and Sales Management
  sales.h / sales.cpp                (also needs expiry.* and substitute.*)

Joins everything
  main.cpp                 main menu that calls module1Menu() ... module4Menu()

HOW TO BUILD
------------
Put ALL files in ONE folder, then:

  Command line :  g++ *.cpp -o medicine_system

  Dev-C++      :  File > New > Project > Console Application > C++ Project
                  Project > Add To Project > select ALL .cpp files
                  (the .h files are picked up automatically)
                  Execute > Rebuild All, then Execute > Run (F11)

  Do NOT add a second main(): only main.cpp has one.

DATA FILES (created automatically in the program's folder)
----------------------------------------------------------
  medicines.txt     inventory           (Module 1 writes, others read/update)
  substitutes.txt   approved pairs      (Module 3)
  sales.txt         sales records       (Module 4)

SAMPLE DATA
-----------
If the inventory is empty when the program starts, 5 sample medicines are
loaded automatically (Module 1 > option 6 loads them again any time).
Their expiry dates are calculated from today's date, so the samples always show:
  101 Paracetamol  - safe, in stock
  102 Dolo 500     - expires in 25 days (30-day warning), OUT OF STOCK
  103 Crocin 500   - already EXPIRED (cannot be sold)
  104 Cetirizine   - 90-day warning, LOW STOCK (8)
  105 Vitamin C    - safe
Approved substitutes loaded: 102 <-> 101 and 102 <-> 103
(103 is expired, so it is never offered as an available alternative.)

To start completely fresh: close the program and delete the three .txt files.

THE SHARED STRUCTURE (agree on this before changing anything!)
--------------------------------------------------------------
struct medicine { id, name, batch, ingredient, strength, form,
                  mfgDay/mfgMonth/mfgYear, expDay/expMonth/expYear,
                  quantity, price };
If one member changes it, every module must be updated together.

SUGGESTED GITHUB COMMITS
------------------------
Each member commits their own files from their own account, e.g.
  Member 1: inventory.h, inventory.cpp
  Member 2: expiry.h, expiry.cpp
  Member 3: substitute.h, substitute.cpp
  Member 4: sales.h, sales.cpp
(common.* and main.cpp can be committed by any one member.)
