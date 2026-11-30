#ifndef WEAPON_MLL_H
#define WEAPON_MLL_H

#include "item.h"

/* =======================================================
   ADT STRUKTUR DATA NONLINIER: MULTI LINKED LIST
   (Parent: Weapon, Child: Attachments terpasang)
   ======================================================= */
typedef struct NodeAttachment* addressAttachment;
typedef struct NodeAttachment {
    Item info;
    char slotType[20];            // "Scope", "Muzzle", "Magazine", "Grip"
    addressAttachment next;       // Menunjuk ke attachment berikutnya
} NodeAttachment;

typedef struct NodeWeapon* addressWeapon;
typedef struct NodeWeapon {
    Item info;
    addressAttachment childMods;  // Pointer ke sub-list anak (Attachments)
    addressWeapon next;           // Pointer ke senjata berikutnya
} NodeWeapon;

typedef struct {
    addressWeapon first;
    int weaponCount;              // Maksimal 2 senjata primer
} ListWeapon;

/* Operasi Primitif Multi Linked List */
void createListWeapon(ListWeapon *LW);
addressWeapon allocateWeaponNode(Item X);
void deallocateWeaponNode(addressWeapon W);
addressAttachment allocateAttachmentNode(Item X, const char slot[]);
void deallocateAttachmentNode(addressAttachment A);
boolean insertWeaponLast(ListWeapon *LW, addressWeapon W);
boolean deleteWeaponNode(ListWeapon *LW, addressWeapon W);
boolean insertAttachmentChild(addressWeapon W, addressAttachment A);
boolean deleteAttachmentChild(addressWeapon W, const char slot[], addressAttachment *A);
addressWeapon searchWeapon(ListWeapon LW, int idWeapon);
void printWeaponMLL(ListWeapon LW);

#endif // WEAPON_MLL_H
