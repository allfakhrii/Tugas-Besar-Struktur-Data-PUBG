#ifndef ITEM_H
#define ITEM_H

#include "boolean.h"

/* =======================================================
   1. TIPE DATA DASAR ITEM (PUBG BATTLEGROUNDS)
   ======================================================= */
typedef struct {
    int idItem;
    char namaItem[50];
    char kategori[20];   // "Weapon", "Attachment", "Medical", "Ammo"
    int weight;          // Bobot item untuk perhitungan beban kapasitas tas
    char subType[20];    // "AR", "SR", "Scope", "Muzzle", "Magazine", "Grip"
} Item;

#endif // ITEM_H
