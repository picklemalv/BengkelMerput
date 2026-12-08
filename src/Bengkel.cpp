#include "Bengkel.h"


// ==========================================
// PARENT LIST
// ==========================================

// Create an empty list of mechanics
void createParent(listMechanic &L) {
    L.first = NULL;
    L.last = NULL;
}

// Search mechanic by name
adrMechanic findParent(listMechanic L, string name) {
    adrMechanic P = L.first;

    while (P != NULL) {
        if (P->info.name == name) {
            return P;
        }
        P = P->next;
    }

    return NULL;
}

// Insert mechanic at the end of the list
void insertParent(listMechanic &L, string name, double handleCC) {
    if (findParent(L, name) != NULL) {
        cout << "Mechanic already exists!\n";
        return;
    }

    adrMechanic P = new mechanic;

    P->info.name = name;
    P->info.handleCC = handleCC;

    P->info.bikes.front = NULL;
    P->info.bikes.rear = NULL;

    P->prev = NULL;
    P->next = NULL;

    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }

    cout << "Mechanic successfully added!\n";
}

// Delete mechanic by name
void deleteParent(listMechanic &L, string name) {
    adrMechanic P = findParent(L, name);

    if (P == NULL) {
        cout << "Mechanic not found!\n";
        return;
    }

    // Delete all bikes belonging to this mechanic
    adrBike B = P->info.bikes.front;

    while (B != NULL) {
        adrBike temp = B;
        B = B->next;
        delete temp;
    }

    // Disconnect mechanic from parent list
    if (P == L.first && P == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }

    delete P;

    cout << "Mechanic successfully deleted!\n";
}

// Print all mechanics
void printParent(listMechanic L) {
    adrMechanic P = L.first;

    if (P == NULL) {
        cout << "Mechanic list is empty!\n";
        return;
    }

    cout << "\n========== MECHANIC LIST ==========\n";

    while (P != NULL) {
        cout << "Name       : " << P->info.name << endl;
        cout << "Handle CC  : " << P->info.handleCC << " cc" << endl;
        cout << "------------------------------\n";

        P = P->next;
    }
}


// ==========================================
// CHILD LIST / QUEUE
// ==========================================

// Create a new bike node
adrBike createChild(string name, double cc, string problems) {
    adrBike B = new bike;

    B->info.name = name;
    B->info.cc = cc;
    B->info.problems = problems;
    B->next = NULL;

    return B;
}

// Search bike by name inside a mechanic's queue
adrBike findChild(adrMechanic P, string name) {
    if (P == NULL) {
        return NULL;
    }

    adrBike B = P->info.bikes.front;

    while (B != NULL) {
        if (B->info.name == name) {
            return B;
        }

        B = B->next;
    }

    return NULL;
}

// Insert bike at the rear of the queue
void insertChild(adrMechanic P, string name, double cc, string problems) {
    if (P == NULL) {
        cout << "Mechanic not found!\n";
        return;
    }

    if (cc > P->info.handleCC) {
        cout << "Bike CC exceeds mechanic's handling capacity!\n";
        return;
    }

    if (findChild(P, name) != NULL) {
        cout << "Bike already exists in this mechanic's queue!\n";
        return;
    }

    adrBike B = createChild(name, cc, problems);

    if (P->info.bikes.front == NULL) {
        P->info.bikes.front = B;
        P->info.bikes.rear = B;
    } else {
        P->info.bikes.rear->next = B;
        P->info.bikes.rear = B;
    }

    cout << "Bike successfully added to queue!\n";
}

// Delete a selected bike from the queue
void deleteChild(adrMechanic P, string name) {
    if (P == NULL) {
        cout << "Mechanic not found!\n";
        return;
    }

    adrBike B = P->info.bikes.front;
    adrBike prec = NULL;

    while (B != NULL && B->info.name != name) {
        prec = B;
        B = B->next;
    }

    if (B == NULL) {
        cout << "Bike not found!\n";
        return;
    }

    if (B == P->info.bikes.front) {
        P->info.bikes.front = B->next;
    } else {
        prec->next = B->next;
    }

    if (B == P->info.bikes.rear) {
        P->info.bikes.rear = prec;
    }

    delete B;

    cout << "Bike successfully deleted!\n";
}

// Print bikes belonging to a mechanic
void printChild(adrMechanic P) {
    if (P == NULL) {
        cout << "Mechanic not found!\n";
        return;
    }

    cout << "\n========== BIKE QUEUE ==========\n";
    cout << "Mechanic: " << P->info.name << endl;
    cout << "Maximum CC: " << P->info.handleCC << endl;

    adrBike B = P->info.bikes.front;

    if (B == NULL) {
        cout << "No bikes in this queue!\n";
        return;
    }

    int i = 1;

    while (B != NULL) {
        cout << "\nBike #" << i << endl;
        cout << "Name     : " << B->info.name << endl;
        cout << "CC       : " << B->info.cc << endl;
        cout << "Problems : " << B->info.problems << endl;

        B = B->next;
        i++;
    }

    cout << "\nFront: " << P->info.bikes.front->info.name;
    cout << "\nRear : " << P->info.bikes.rear->info.name << endl;
}


// ==========================================
// MULTI LINKED LIST
// ==========================================

// Print all mechanics and their respective bikes
void printAll(listMechanic L) {
    adrMechanic P = L.first;

    if (P == NULL) {
        cout << "Multi Linked List is empty!\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "       BENGKEL MOTOR MANAGEMENT\n";
    cout << "========================================\n";

    while (P != NULL) {
        cout << "\nMECHANIC: " << P->info.name << endl;
        cout << "Handling Capacity: "
             << P->info.handleCC << " cc" << endl;

        cout << "----------------------------------------\n";

        adrBike B = P->info.bikes.front;

        if (B == NULL) {
            cout << "No bikes assigned.\n";
        }

        int i = 1;

        while (B != NULL) {
            cout << i << ". " << B->info.name
                 << " | " << B->info.cc << " cc"
                 << " | " << B->info.problems << endl;

            B = B->next;
            i++;
        }

        cout << "========================================\n";

        P = P->next;
    }
}

