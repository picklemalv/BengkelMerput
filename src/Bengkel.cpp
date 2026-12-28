#include "Bengkel.h"

// ================= QUEUE =================
Queue createQueue() {
    Queue Q;
    Q.head = NULL;
    Q.tail = NULL;
    return Q;
}

bool isEmpty(Queue Q) {
    return Q.head == NULL;
}

Adr_Queue allocate_bike(Infotype_Bike x) {
    Adr_Queue P = new Elm_Queue;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void enqueue(Queue &Q, Adr_Queue P) {
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        P->prev = Q.tail;
        Q.tail->next = P;
        Q.tail = P;
    }
}

void dequeue(Queue &Q, Adr_Queue &P) {
    P = Q.head;
    if (!isEmpty(Q)) {
        if (Q.head != Q.tail) {
            Q.head = P->next;
            P->next = NULL;
            Q.head->prev = NULL;
        } else {
            Q.head = NULL;
            Q.tail = NULL;
        }
    }
}

Adr_Queue front(Queue Q) {
    return Q.head;
}

int size(Queue Q) {
    int result = 0;
    Adr_Queue P = Q.head;
    while (P != NULL) {
        result++;
        P = P->next;
    }
    return result;
}

// ================= LIST MEKANIK =================
void createList(List_Mechanic &L) {
    L.first = NULL;
}

Adr_Mechanic allocate_mechanic(Infotype_Mechanic x) {
    Adr_Mechanic P = new Elm_Mechanic;
    P->info = x;
    P->next = NULL;
    P->bike = createQueue();
    return P;
}

Adr_Mechanic search_mechanic(List_Mechanic L, string name) {
    Adr_Mechanic P = L.first;
    while (P != NULL && P->info.name != name) {
        P = P->next;
    }
    return P;
}

void insert_last_mechanic(List_Mechanic &L, Adr_Mechanic P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        Adr_Mechanic Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void del_mechanic(List_Mechanic &L, string name) {
    Adr_Mechanic P = search_mechanic(L, name);
    if (P == NULL) {
        cout << "Mekanik tidak ditemukan\n";
        return;
    }
    // kosongkan queue motor
    Adr_Queue R;
    while (!isEmpty(P->bike)) {
        dequeue(P->bike, R);
        delete R;
    }
    // hapus mekanik dari list
    if (P == L.first) {
        L.first = P->next;
    } else {
        Adr_Mechanic Q = L.first;
        while (Q->next != P) {
            Q = Q->next;
        }
        Q->next = P->next;
    }
    delete P;
    cout << "Mekanik dihapus\n";
}

// ================= MLL =================
bool add_bike(List_Mechanic &L, string name, Infotype_Bike x) {
    Adr_Mechanic P = search_mechanic(L, name);
    if (P == NULL) {
        cout << "Mekanik tidak ditemukan\n";
    } else if (x.cc > P->info.handleCC) {
        cout << "CC motor melebihi kemampuan mekanik\n";
    } else {
        enqueue(P->bike, allocate_bike(x));
        return true;
    }
    return false;
}

void del_bike(List_Mechanic &L, string name) {
    Adr_Mechanic P = search_mechanic(L, name);
    if (P == NULL) {
        cout << "Mekanik tidak ditemukan\n";
        return;
    }
    Adr_Queue R;
    dequeue(P->bike, R);
    if (R == NULL) {
        cout << "Antrean kosong\n";
    } else {
        cout << "Motor selesai: " << R->info.name << endl;
        delete R;
    }
}

Adr_Queue search_bike(List_Mechanic L, string name, string bike) {
    Adr_Mechanic P = search_mechanic(L, name);
    if (P == NULL) {
        return NULL;
    }
    Adr_Queue R = front(P->bike);
    while (R != NULL && R->info.name != bike) {
        R = R->next;
    }
    return R;
}

void print_bike(Adr_Mechanic P) {
    cout << "\nMekanik: " << P->info.name << " (maks " << P->info.handleCC
         << " cc), jumlah antrean: " << size(P->bike) << endl;
    Adr_Queue R = front(P->bike);
    while (R != NULL) {
        cout << "  - " << R->info.name << " | " << R->info.cc << " cc | "
             << R->info.problems << endl;
        R = R->next;
    }
}

void print_all(List_Mechanic L) {
    Adr_Mechanic P = L.first;
    if (P == NULL) {
        cout << "List kosong\n";
    }
    while (P != NULL) {
        print_bike(P);
        P = P->next;
    }
}
