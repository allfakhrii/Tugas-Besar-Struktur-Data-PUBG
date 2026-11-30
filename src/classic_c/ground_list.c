#include "ground_list.h"
#include <stdio.h>
#include <stdlib.h>

void createListGround(ListGround *L) {
    if (!L) return;
    L->first = NULL;
    L->last = NULL;
    L->totalCount = 0;
}

addressGround allocateGroundNode(Item X) {
    addressGround P = (addressGround)malloc(sizeof(NodeGround));
    if (P != NULL) {
        P->info = X;
        P->prev = NULL;
        P->next = NULL;
    }
    return P;
}

void deallocateGroundNode(addressGround P) {
    if (P != NULL) {
        free(P);
    }
}

void insertGroundLast(ListGround *L, addressGround P) {
    if (!L || !P) return;
    P->next = NULL;
    P->prev = NULL;

    if (L->first == NULL) {
        L->first = P;
        L->last = P;
    } else {
        P->prev = L->last;
        L->last->next = P;
        L->last = P;
    }
    L->totalCount++;
}

void deleteGroundNode(ListGround *L, addressGround P) {
    if (!L || !P || L->first == NULL) return;

    if (L->first == P && L->last == P) {
        L->first = NULL;
        L->last = NULL;
    } else if (P == L->first) {
        L->first = P->next;
        if (L->first != NULL) {
            L->first->prev = NULL;
        }
    } else if (P == L->last) {
        L->last = P->prev;
        if (L->last != NULL) {
            L->last->next = NULL;
        }
    } else {
        // Penghapusan instan O(1) di sembarang posisi
        if (P->prev != NULL) P->prev->next = P->next;
        if (P->next != NULL) P->next->prev = P->prev;
    }

    P->prev = NULL;
    P->next = NULL;
    L->totalCount--;
}

addressGround searchGroundItem(ListGround L, int idItem) {
    addressGround curr = L.first;
    while (curr != NULL) {
        if (curr->info.idItem == idItem) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

void printGroundList(ListGround L) {
    if (L.first == NULL) {
        printf("  (Area sekitar kosong / tidak ada item di tanah)\n");
        return;
    }
    addressGround curr = L.first;
    int idx = 1;
    while (curr != NULL) {
        printf("  %2d. [ID: %3d] %-22s | Kat: %-10s | Bobot: %2d WT | Ref: %p\n",
               idx++, curr->info.idItem, curr->info.namaItem,
               curr->info.kategori, curr->info.weight, (void*)curr);
        curr = curr->next;
    }
}
