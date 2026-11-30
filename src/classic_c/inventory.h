#ifndef INVENTORY_H
#define INVENTORY_H

#include "item.h"
#include "ground_list.h"
#include "weapon_mll.h"

/* =======================================================
   TIPE DATA PEMAIN & STATUS INVENTORI
   ======================================================= */
typedef struct {
    char playerName[50];
    int backpackLevel;            // 0: Polos (100), 1: 150, 2: 200, 3: 250
    int currentWeight;
    int maxWeight;
    ListGround bagItems;          // Item umum dalam tas (Doubly Linked List)
    ListWeapon equippedWeapons;   // Senjata & modifikasi (Multi Linked List)
} Player;

/* Subprogram Logika Mekanik Game */
void initPlayer(Player *P, const char name[]);
void setBackpackLevel(Player *P, int level);
boolean LootItem(Player *P, ListGround *G, int idItem);
boolean EquipAttachment(Player *P, int idWeapon, int idAttachmentItem);
boolean UnequipAttachment(Player *P, ListGround *G, int idWeapon, const char slot[]);
boolean DropItemToGround(Player *P, ListGround *G, int idItem);
void UnequipWeaponCascade(Player *P, ListGround *G, int idWeapon);

#endif // INVENTORY_H
