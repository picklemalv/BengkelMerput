#include <iostream>
#include "Bengkel.h"
using namespace std;

int main() {
    listMechanic L;

    createParent(L);

    // ======================================
    // INITIAL DATA (3 PARENTS, 5 CHILDREN)
    // ======================================

    insertParent(L, "John", 160);
    insertParent(L, "Errick", 600);
    insertParent(L, "Paul", 1400);

    adrMechanic P;

    P = findParent(L, "John");
    insertChild(P, "Yamaha_Vega_R", 110, "Front_brake_fluid");
    insertChild(P, "Honda_Vario_160", 156.9, "Oil_change");

    P = findParent(L, "Errick");
    insertChild(P, "Yamaha_NMAX", 200, "Disc_brake_mod");
    insertChild(P, "Yamaha_R25", 249.5, "Steering_bearing");

    P = findParent(L, "Paul");
    insertChild(P, "Ducati_1199_P", 1198, "Cooling_problems");


    // ======================================
    // MENU
    // ======================================

    int choice;

    do {
        cout << "\n========== BENGKEL MOTOR ==========\n";
        cout << "1. Insert Mechanic\n";
        cout << "2. Delete Mechanic\n";
        cout << "3. Search Mechanic\n";
        cout << "4. Print All Mechanics\n";
        cout << "5. Insert Bike\n";
        cout << "6. Delete Bike\n";
        cout << "7. Search Bike\n";
        cout << "8. Print Bikes by Mechanic\n";
        cout << "9. Print All (Multi Linked List)\n";
        cout << "0. Exit\n";
        cout << "==================================\n";
        cout << "Choose: ";
        cin >> choice;

        string mechanicName;
        string bikeName;
        string problems;
        double handleCC;
        double cc;

        adrMechanic P;
        adrBike B;

        switch (choice) {

            // ==================================
            // INSERT PARENT
            // ==================================

            case 1:
                cout << "Mechanic name: ";
                cin >> mechanicName;

                cout << "Handling capacity (CC): ";
                cin >> handleCC;

                insertParent(L, mechanicName, handleCC);
                break;


            // ==================================
            // DELETE PARENT
            // ==================================

            case 2:
                cout << "Mechanic name to delete: ";
                cin >> mechanicName;

                deleteParent(L, mechanicName);
                break;


            // ==================================
            // SEARCH PARENT
            // ==================================

            case 3:
                cout << "Mechanic name to search: ";
                cin >> mechanicName;

                P = findParent(L, mechanicName);

                if (P != NULL) {
                    cout << "\nMechanic found!\n";
                    cout << "Name: " << P->info.name << endl;
                    cout << "Handling CC: "
                         << P->info.handleCC << endl;
                } else {
                    cout << "Mechanic not found!\n";
                }
                break;


            // ==================================
            // PRINT PARENT
            // ==================================

            case 4:
                printParent(L);
                break;


            // ==================================
            // INSERT CHILD
            // ==================================

            case 5:
                cout << "Mechanic name: ";
                cin >> mechanicName;

                P = findParent(L, mechanicName);

                if (P == NULL) {
                    cout << "Mechanic not found!\n";
                    break;
                }

                cout << "Bike name: ";
                cin >> bikeName;

                cout << "Bike CC: ";
                cin >> cc;

                cout << "Bike problem (use_underscore): ";
                cin >> problems;

                insertChild(P, bikeName, cc, problems);
                break;


            // ==================================
            // DELETE CHILD
            // ==================================

            case 6:
                cout << "Mechanic name: ";
                cin >> mechanicName;

                P = findParent(L, mechanicName);

                if (P == NULL) {
                    cout << "Mechanic not found!\n";
                    break;
                }

                cout << "Bike name to delete: ";
                cin >> bikeName;

                deleteChild(P, bikeName);
                break;


            // ==================================
            // SEARCH CHILD
            // ==================================

            case 7:
                cout << "Mechanic name: ";
                cin >> mechanicName;

                P = findParent(L, mechanicName);

                if (P == NULL) {
                    cout << "Mechanic not found!\n";
                    break;
                }

                cout << "Bike name to search: ";
                cin >> bikeName;

                B = findChild(P, bikeName);

                if (B != NULL) {
                    cout << "\nBike found!\n";
                    cout << "Name: " << B->info.name << endl;
                    cout << "CC: " << B->info.cc << endl;
                    cout << "Problem: "
                         << B->info.problems << endl;
                } else {
                    cout << "Bike not found!\n";
                }
                break;


            // ==================================
            // PRINT CHILD
            // ==================================

            case 8:
                cout << "Mechanic name: ";
                cin >> mechanicName;

                P = findParent(L, mechanicName);

                printChild(P);
                break;


            // ==================================
            // PRINT ALL
            // ==================================

            case 9:
                printAll(L);
                break;


            // ==================================
            // EXIT
            // ==================================

            case 0:
                cout << "Exiting program...\n";
                break;


            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    // ======================================
    // DEALLOCATE REMAINING MEMORY
    // ======================================

    while (L.first != NULL) {
        deleteParent(L, L.first->info.name);
    }

    cout << "All allocated memory released.\n";

    return 0;
}

