#include "catalog.h"

int main()
{
    int K;
    cout << "Enter K (digit from your registration number): ";
    if (!(cin >> K) || K < 0 || K > 9) return 1;

    BookCatalogADT* catalog = nullptr;
    if (K % 2 == 0)
    {
        cout << "\nK = " << K << " is EVEN -> implementation: ARRAY (capacity 10)\n\n";
        catalog = new ArrayCatalog();
    }
    else
    {
        cout << "\nK = " << K << " is ODD  -> implementation: SINGLY LINKED LIST\n\n";
        catalog = new LinkedCatalog();
    }

    runScenario(*catalog, K);          // PART (c): the eight operations
    delete catalog;

    cout << "\n===== PART (e) DEMONSTRATION: same ADT, other implementation =====\n";
    BookCatalogADT* other = (K % 2 == 0)
                            ? static_cast<BookCatalogADT*>(new LinkedCatalog())
                            : static_cast<BookCatalogADT*>(new ArrayCatalog());
    runScenario(*other, K);
    delete other;

    return 0;
}