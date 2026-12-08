#ifndef BENGKEL_H
#define BENGKEL_H
#include <iostream>
#include <string>
using namespace std;

struct bike;
typedef bike* adrBike;

struct infoBike{
    string name;
    double cc;
    string problems;
};

struct bike{
    infoBike info;
    adrBike next;
};

struct queueBike{
    adrBike front;
    adrBike rear;
};

struct mechanic;
typedef mechanic* adrMechanic;

struct infoMechanic{
    string name;
    double handleCC;
    queueBike bikes;
};

struct mechanic{
    adrMechanic prev;
    infoMechanic info;
    adrMechanic next;
};

struct listMechanic{
    adrMechanic first;
    adrMechanic last;
};

// Parent List
void createParent(listMechanic &L);
adrMechanic findParent(listMechanic L, string name);
void insertParent(listMechanic &L, string name, double handleCC);
void deleteParent(listMechanic &L, string name);
void printParent(listMechanic L);

// Child List / Queue
adrBike createChild(string name, double cc, string problems);
adrBike findChild(adrMechanic P, string name);
void insertChild(adrMechanic P, string name, double cc, string problems);
void deleteChild(adrMechanic P, string name);
void printChild(adrMechanic P);

// Multi Linked List
void printAll(listMechanic L);

#endif // BENGKEL_H
