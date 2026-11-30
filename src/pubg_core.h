#ifndef PUBG_CORE_H
#define PUBG_CORE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* =======================================================
   1. TIPE DATA DASAR ITEM
   ======================================================= */
typedef struct {
    int idItem;
    char namaItem[50];
    char kategori[20];   // "Weapon", "Attachment", "Medical", "Ammo"
    int weight;          // Bobot item untuk perhitungan kapasitas tas
    char subType[20];    // "AR", "DMR", "SR", "Scope", "Muzzle", "Magazine", "Grip"
} Item;

/* =======================================================
   2. ADT STRUKTUR DATA LINIER: DOUBLY LINKED LIST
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

/* =======================================================
   3. ADT STRUKTUR DATA NONLINIER: MULTI LINKED LIST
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

/* =======================================================
   4. TIPE DATA PEMAIN & STATUS INVENTORI
   ======================================================= */
typedef struct {
    char playerName[50];
    int backpackLevel;            // 0: Polos (100), 1: 150, 2: 200, 3: 250
    int currentWeight;
    int maxWeight;
    ListGround bagItems;          // Item umum dalam tas (Doubly Linked List)
    ListWeapon equippedWeapons;   // Senjata & modifikasi (Multi Linked List)
} Player;

/* =======================================================
   5. OPERASI PRIMITIF DOUBLY LINKED LIST (GROUND & BAG)
   ======================================================= */
void createListGround(ListGround *L);
addressGround allocateGroundNode(Item X);
void deallocateGroundNode(addressGround P);
void insertGroundLast(ListGround *L, addressGround P);
void deleteGroundNode(ListGround *L, addressGround P);
addressGround searchGroundItem(ListGround L, int idItem);

/* =======================================================
   6. OPERASI PRIMITIF MULTI LINKED LIST (WEAPONS & MODS)
   ======================================================= */
void createListWeapon(ListWeapon *LW);
addressWeapon allocateWeaponNode(Item X);
void deallocateWeaponNode(addressWeapon W);
addressAttachment allocateAttachmentNode(Item X, const char slot[]);
void deallocateAttachmentNode(addressAttachment A);
bool insertWeaponLast(ListWeapon *LW, addressWeapon W);
bool deleteWeaponNode(ListWeapon *LW, addressWeapon W);
bool insertAttachmentChild(addressWeapon W, addressAttachment A);
bool deleteAttachmentChild(addressWeapon W, const char slot[], addressAttachment *A);
addressWeapon searchWeapon(ListWeapon LW, int idWeapon);

/* =======================================================
   7. SUBPROGRAM LOGIKA MEKANIK GAME
   ======================================================= */
void initPlayer(Player *P, const char name[]);
void setBackpackLevel(Player *P, int level);
bool LootItem(Player *P, ListGround *G, int idItem, char *outMsg, size_t msgLen);
bool EquipWeaponDirect(Player *P, ListGround *G, int idWeapon, char *outMsg, size_t msgLen);
bool EquipAttachment(Player *P, int idWeapon, int idAttachmentItem, char *outMsg, size_t msgLen);
bool UnequipAttachment(Player *P, ListGround *G, int idWeapon, const char slot[], char *outMsg, size_t msgLen);
bool DropItemToGround(Player *P, ListGround *G, int idItem, char *outMsg, size_t msgLen);
void UnequipWeaponCascade(Player *P, ListGround *G, int idWeapon, char *outMsg, size_t msgLen);

/* Helper data generator */
void populateDefaultGroundLoot(ListGround *G);

#ifdef __cplusplus
}
#endif

#endif // PUBG_CORE_H
