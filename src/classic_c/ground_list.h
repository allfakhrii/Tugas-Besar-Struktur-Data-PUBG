#ifndef GROUND_LIST_H
#define GROUND_LIST_H

#include "item.h"

/* =======================================================
   ADT STRUKTUR DATA LINIER: DOUBLY LINKED LIST
   (Digunakan untuk Ground Loot dan Item Umum di Tas)
   ======================================================= */
typedef struct NodeGround* addressGround;
typedef struct NodeGround {
    Item info;
    addressGround prev;
    addressGround next;
} NodeGround;

typedef struct {
    addressGround first;
    addressGround last;
    int totalCount;
} ListGround;

/* Operasi Primitif Doubly Linked List */
void createListGround(ListGround *L);
addressGround allocateGroundNode(Item X);
void deallocateGroundNode(addressGround P);
void insertGroundLast(ListGround *L, addressGround P);
void deleteGroundNode(ListGround *L, addressGround P);
addressGround searchGroundItem(ListGround L, int idItem);
void printGroundList(ListGround L);

#endif // GROUND_LIST_H
