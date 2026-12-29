#ifndef BENGKEL_H
#define BENGKEL_H
#include <iostream>
#include <string>
using namespace std;


struct Infotype_Bike {
    string name;
    double cc;
    string problems;
};

typedef struct Elm_Queue *Adr_Queue;

struct Elm_Queue {
    Infotype_Bike info;
    Adr_Queue next;
    Adr_Queue prev;
};

struct Queue {
    Adr_Queue head;
    Adr_Queue tail;
};

struct Infotype_Mechanic {
    string name;
    double handleCC;
};

typedef struct Elm_Mechanic *Adr_Mechanic;

struct Elm_Mechanic {
    Infotype_Mechanic info;
    Adr_Mechanic next;
    Queue bike;
};

struct List_Mechanic {
    Adr_Mechanic first;
};


Queue createQueue();
bool isEmpty(Queue Q);
Adr_Queue allocate_bike(Infotype_Bike x);
void enqueue(Queue &Q, Adr_Queue P);
void dequeue(Queue &Q, Adr_Queue &P);
Adr_Queue front(Queue Q);
int size(Queue Q);
void createList(List_Mechanic &L);
Adr_Mechanic allocate_mechanic(Infotype_Mechanic x);
Adr_Mechanic search_mechanic(List_Mechanic L, string name);
void insert_last_mechanic(List_Mechanic &L, Adr_Mechanic P);
void del_mechanic(List_Mechanic &L, string name);
bool add_bike(List_Mechanic &L, string name, Infotype_Bike x);
void del_bike(List_Mechanic &L, string name);
Adr_Queue search_bike(List_Mechanic L, string name, string bike);
void print_bike(Adr_Mechanic P);
void print_all(List_Mechanic L);

#endif
