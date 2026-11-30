#include "pubg_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =======================================================
   OPERASI PRIMITIF DOUBLY LINKED LIST
   ======================================================= */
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
        // Node di tengah: O(1) penghapusan instan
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

/* =======================================================
   OPERASI PRIMITIF MULTI LINKED LIST
   ======================================================= */
void createListWeapon(ListWeapon *LW) {
    if (!LW) return;
    LW->first = NULL;
    LW->weaponCount = 0;
}

addressWeapon allocateWeaponNode(Item X) {
    addressWeapon W = (addressWeapon)malloc(sizeof(NodeWeapon));
    if (W != NULL) {
        W->info = X;
        W->childMods = NULL;
        W->next = NULL;
    }
    return W;
}

void deallocateWeaponNode(addressWeapon W) {
    if (!W) return;
    // Bersihkan semua node anak (child attachments)
    addressAttachment curr = W->childMods;
    while (curr != NULL) {
        addressAttachment nextMod = curr->next;
        free(curr);
        curr = nextMod;
    }
    free(W);
}

addressAttachment allocateAttachmentNode(Item X, const char slot[]) {
    addressAttachment A = (addressAttachment)malloc(sizeof(NodeAttachment));
    if (A != NULL) {
        A->info = X;
        strncpy(A->slotType, slot, sizeof(A->slotType) - 1);
        A->slotType[sizeof(A->slotType) - 1] = '\0';
        A->next = NULL;
    }
    return A;
}

void deallocateAttachmentNode(addressAttachment A) {
    if (A != NULL) {
        free(A);
    }
}

bool insertWeaponLast(ListWeapon *LW, addressWeapon W) {
    if (!LW || !W) return false;
    if (LW->weaponCount >= 2) return false; // Maksimal 2 senjata primer

    W->next = NULL;
    if (LW->first == NULL) {
        LW->first = W;
    } else {
        addressWeapon curr = LW->first;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = W;
    }
    LW->weaponCount++;
    return true;
}

bool deleteWeaponNode(ListWeapon *LW, addressWeapon W) {
    if (!LW || !W || LW->first == NULL) return false;

    if (LW->first == W) {
        LW->first = W->next;
        W->next = NULL;
        LW->weaponCount--;
        return true;
    }

    addressWeapon curr = LW->first;
    while (curr->next != NULL && curr->next != W) {
        curr = curr->next;
    }

    if (curr->next == W) {
        curr->next = W->next;
        W->next = NULL;
        LW->weaponCount--;
        return true;
    }

    return false;
}

bool insertAttachmentChild(addressWeapon W, addressAttachment A) {
    if (!W || !A) return false;

    // Periksa apakah slot tersebut sudah terisi pada rantai childMods
    addressAttachment curr = W->childMods;
    while (curr != NULL) {
        if (strcmp(curr->slotType, A->slotType) == 0) {
            return false; // Slot sudah terisi!
        }
        curr = curr->next;
    }

    // Sisipkan ke list anak (di depan)
    A->next = W->childMods;
    W->childMods = A;

    return true;
}

bool deleteAttachmentChild(addressWeapon W, const char slot[], addressAttachment *A) {
    if (!W || !A || W->childMods == NULL) return false;

    addressAttachment prev = NULL;
    addressAttachment curr = W->childMods;

    while (curr != NULL) {
        if (strcmp(curr->slotType, slot) == 0) {
            if (prev == NULL) {
                W->childMods = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = NULL;
            *A = curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    *A = NULL;
    return false;
}

addressWeapon searchWeapon(ListWeapon LW, int idWeapon) {
    addressWeapon curr = LW.first;
    while (curr != NULL) {
        if (curr->info.idItem == idWeapon) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* =======================================================
   SUBPROGRAM LOGIKA MEKANIK GAME
   ======================================================= */
void initPlayer(Player *P, const char name[]) {
    if (!P) return;
    strncpy(P->playerName, name, sizeof(P->playerName) - 1);
    P->playerName[sizeof(P->playerName) - 1] = '\0';
    P->backpackLevel = 2;  // Level 2 Military Backpack (200 poin)
    P->currentWeight = 0;
    P->maxWeight = 200;
    createListGround(&(P->bagItems));
    createListWeapon(&(P->equippedWeapons));
}

void setBackpackLevel(Player *P, int level) {
    if (!P) return;
    if (level < 0) level = 0;
    if (level > 3) level = 3;
    P->backpackLevel = level;
    switch (level) {
        case 0: P->maxWeight = 100; break;
        case 1: P->maxWeight = 150; break;
        case 2: P->maxWeight = 200; break;
        case 3: P->maxWeight = 250; break;
        default: P->maxWeight = 100; break;
    }
}

bool LootItem(Player *P, ListGround *G, int idItem, char *outMsg, size_t msgLen) {
    if (!P || !G) return false;

    addressGround nodeTarget = searchGroundItem(*G, idItem);
    if (nodeTarget == NULL) {
        snprintf(outMsg, msgLen, "Item (ID: %d) tidak ditemukan di area tanah!", idItem);
        return false;
    }

    // Jika item adalah Weapon dan slot senjata masih ada tempat (< 2),
    // langsung pasang ke equippedWeapons (mekanik PUBG alami)!
    if (strcmp(nodeTarget->info.kategori, "Weapon") == 0 && P->equippedWeapons.weaponCount < 2) {
        Item itemWep = nodeTarget->info;
        deleteGroundNode(G, nodeTarget);
        deallocateGroundNode(nodeTarget);

        addressWeapon newWeapon = allocateWeaponNode(itemWep);
        insertWeaponLast(&(P->equippedWeapons), newWeapon);
        snprintf(outMsg, msgLen, "[EQUIP AUTO] Senjata %s langsung dipasang ke Slot Senjata!", itemWep.namaItem);
        return true;
    }

    // Untuk item umum (atau senjata jika slot primer penuh): periksa kapasitas tas
    if (P->currentWeight + nodeTarget->info.weight > P->maxWeight) {
        snprintf(outMsg, msgLen, "Kapasitas tas penuh! (Beban saat ini: %d/%d, Butuh: %d)",
                 P->currentWeight, P->maxWeight, nodeTarget->info.weight);
        return false;
    }

    // Pindahkan node secara langsung dari Ground List ke Bag Items (Doubly Linked List)
    Item lootedItem = nodeTarget->info;
    deleteGroundNode(G, nodeTarget);
    insertGroundLast(&(P->bagItems), nodeTarget);
    P->currentWeight += lootedItem.weight;

    snprintf(outMsg, msgLen, "[LOOT SUKSES] Berhasil mengambil %s (+%d WT). Beban tas: %d/%d",
             lootedItem.namaItem, lootedItem.weight, P->currentWeight, P->maxWeight);
    return true;
}

bool EquipWeaponDirect(Player *P, ListGround *G, int idWeapon, char *outMsg, size_t msgLen) {
    if (!P) return false;
    if (P->equippedWeapons.weaponCount >= 2) {
        snprintf(outMsg, msgLen, "Kedua slot senjata sudah penuh! Lepas salah satu senjata terlebih dahulu.");
        return false;
    }

    // Cek di tas terlebih dahulu
    addressGround inBag = searchGroundItem(P->bagItems, idWeapon);
    if (inBag != NULL) {
        Item itemWep = inBag->info;
        deleteGroundNode(&(P->bagItems), inBag);
        P->currentWeight -= itemWep.weight;
        deallocateGroundNode(inBag);

        addressWeapon newWeapon = allocateWeaponNode(itemWep);
        insertWeaponLast(&(P->equippedWeapons), newWeapon);
        snprintf(outMsg, msgLen, "Senjata %s berhasil di-equip dari tas!", itemWep.namaItem);
        return true;
    }

    // Jika tidak ada di tas, cek di ground
    if (G != NULL) {
        addressGround onGround = searchGroundItem(*G, idWeapon);
        if (onGround != NULL && strcmp(onGround->info.kategori, "Weapon") == 0) {
            Item itemWep = onGround->info;
            deleteGroundNode(G, onGround);
            deallocateGroundNode(onGround);

            addressWeapon newWeapon = allocateWeaponNode(itemWep);
            insertWeaponLast(&(P->equippedWeapons), newWeapon);
            snprintf(outMsg, msgLen, "Senjata %s berhasil diambil dan di-equip!", itemWep.namaItem);
            return true;
        }
    }

    snprintf(outMsg, msgLen, "Senjata (ID: %d) tidak ditemukan!", idWeapon);
    return false;
}

bool EquipAttachment(Player *P, int idWeapon, int idAttachmentItem, char *outMsg, size_t msgLen) {
    if (!P) return false;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    if (wepNode == NULL) {
        snprintf(outMsg, msgLen, "Senjata target (ID: %d) tidak ditemukan di daftar senjata terpasang!", idWeapon);
        return false;
    }

    addressGround itemModNode = searchGroundItem(P->bagItems, idAttachmentItem);
    if (itemModNode == NULL) {
        snprintf(outMsg, msgLen, "Attachment (ID: %d) tidak ditemukan di dalam tas!", idAttachmentItem);
        return false;
    }

    if (strcmp(itemModNode->info.kategori, "Attachment") != 0) {
        snprintf(outMsg, msgLen, "%s bukan sebuah attachment!", itemModNode->info.namaItem);
        return false;
    }

    char targetSlot[20];
    strncpy(targetSlot, itemModNode->info.subType, sizeof(targetSlot) - 1);
    targetSlot[sizeof(targetSlot) - 1] = '\0';
    if (strlen(targetSlot) == 0) {
        strncpy(targetSlot, "Scope", sizeof(targetSlot) - 1);
    }

    // Cek apakah slot sudah terisi
    addressAttachment childIter = wepNode->childMods;
    while (childIter != NULL) {
        if (strcmp(childIter->slotType, targetSlot) == 0) {
            snprintf(outMsg, msgLen, "Slot [%s] sudah terisi oleh %s pada senjata %s!",
                     targetSlot, childIter->info.namaItem, wepNode->info.namaItem);
            return false;
        }
        childIter = childIter->next;
    }

    // Pindahkan dari tas ke sub-list anak senjata
    Item modInfo = itemModNode->info;
    deleteGroundNode(&(P->bagItems), itemModNode);
    P->currentWeight -= modInfo.weight;
    deallocateGroundNode(itemModNode);

    // Alokasikan node attachment anak
    addressAttachment nodeAnakBaru = allocateAttachmentNode(modInfo, targetSlot);
    insertAttachmentChild(wepNode, nodeAnakBaru);

    snprintf(outMsg, msgLen, "[MOD ATTACHED] %s berhasil dipasang pada slot [%s] %s! (Beban tas berkurang -%d WT)",
             modInfo.namaItem, targetSlot, wepNode->info.namaItem, modInfo.weight);
    return true;
}

bool UnequipAttachment(Player *P, ListGround *G, int idWeapon, const char slot[], char *outMsg, size_t msgLen) {
    if (!P) return false;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    if (wepNode == NULL) {
        snprintf(outMsg, msgLen, "Senjata (ID: %d) tidak ditemukan!", idWeapon);
        return false;
    }

    addressAttachment detachedMod = NULL;
    if (!deleteAttachmentChild(wepNode, slot, &detachedMod) || detachedMod == NULL) {
        snprintf(outMsg, msgLen, "Tidak ada attachment di slot [%s] pada %s!", slot, wepNode->info.namaItem);
        return false;
    }

    Item modItem = detachedMod->info;
    deallocateAttachmentNode(detachedMod);

    // Coba masukkan kembali ke tas jika muat
    if (P->currentWeight + modItem.weight <= P->maxWeight) {
        addressGround newBagNode = allocateGroundNode(modItem);
        insertGroundLast(&(P->bagItems), newBagNode);
        P->currentWeight += modItem.weight;
        snprintf(outMsg, msgLen, "[DETACH] %s dicopot dan dikembalikan ke tas (+%d WT).",
                 modItem.namaItem, modItem.weight);
    } else {
        // Jika tas penuh, jatuhkan langsung ke tanah (Ground Loot)
        if (G != NULL) {
            addressGround newGroundNode = allocateGroundNode(modItem);
            insertGroundLast(G, newGroundNode);
            snprintf(outMsg, msgLen, "[DETACH] Tas penuh! %s terjatuh ke tanah (Ground Loot).", modItem.namaItem);
        } else {
            snprintf(outMsg, msgLen, "[DETACH] Tas penuh dan tanah tidak valid!");
        }
    }
    return true;
}

bool DropItemToGround(Player *P, ListGround *G, int idItem, char *outMsg, size_t msgLen) {
    if (!P || !G) return false;

    addressGround nodeTarget = searchGroundItem(P->bagItems, idItem);
    if (nodeTarget == NULL) {
        snprintf(outMsg, msgLen, "Item (ID: %d) tidak ditemukan di tas!", idItem);
        return false;
    }

    Item droppedItem = nodeTarget->info;
    deleteGroundNode(&(P->bagItems), nodeTarget);
    insertGroundLast(G, nodeTarget);
    P->currentWeight -= droppedItem.weight;
    if (P->currentWeight < 0) P->currentWeight = 0;

    snprintf(outMsg, msgLen, "[DROP SUKSES] %s dibuang ke tanah. Beban tas berkurang (-%d WT).",
             droppedItem.namaItem, droppedItem.weight);
    return true;
}

void UnequipWeaponCascade(Player *P, ListGround *G, int idWeapon, char *outMsg, size_t msgLen) {
    if (!P || !G) return;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    if (wepNode == NULL) {
        snprintf(outMsg, msgLen, "Senjata (ID: %d) tidak ditemukan!", idWeapon);
        return;
    }

    int detachedCount = 0;

    // 1. Cascade seluruh child attachments
    addressAttachment currMod = wepNode->childMods;
    while (currMod != NULL) {
        addressAttachment nextMod = currMod->next;
        Item modItem = currMod->info;
        detachedCount++;

        // Simpan ke tas jika muat, jika tidak jatuhkan ke tanah
        if (P->currentWeight + modItem.weight <= P->maxWeight) {
            addressGround newBagMod = allocateGroundNode(modItem);
            insertGroundLast(&(P->bagItems), newBagMod);
            P->currentWeight += modItem.weight;
        } else {
            addressGround newGndMod = allocateGroundNode(modItem);
            insertGroundLast(G, newGndMod);
        }

        free(currMod);
        currMod = nextMod;
    }
    wepNode->childMods = NULL;

    // 2. Lepas senjata dari MLL equippedWeapons dan jatuhkan ke tanah
    Item wepItem = wepNode->info;
    deleteWeaponNode(&(P->equippedWeapons), wepNode);
    free(wepNode);

    addressGround groundWep = allocateGroundNode(wepItem);
    insertGroundLast(G, groundWep);

    snprintf(outMsg, msgLen, "[CASCADE UNEQUIP] %s dilepas ke tanah beserta %d attachment yang terpasang!",
             wepItem.namaItem, detachedCount);
}

/* =======================================================
   DEFAULT DATA LOOT GENERATOR
   ======================================================= */
void populateDefaultGroundLoot(ListGround *G) {
    if (!G) return;

    // Senjata
    Item items[] = {
        {101, "M416", "Weapon", 40, "AR"},
        {102, "Kar98k", "Weapon", 45, "SR"},
        {103, "Beryl M762", "Weapon", 42, "AR"},
        
        // Attachments
        {201, "Compensator AR", "Attachment", 10, "Muzzle"},
        {202, "4x ACOG Scope", "Attachment", 15, "Scope"},
        {203, "Ext. Quickdraw Mag AR", "Attachment", 15, "Magazine"},
        {204, "Vertical Foregrip", "Attachment", 10, "Grip"},
        {205, "Suppressor AR", "Attachment", 12, "Muzzle"},
        {206, "8x CQBSS Scope", "Attachment", 20, "Scope"},
        {207, "Red Dot Sight", "Attachment", 10, "Scope"},
        
        // Item Medis & Perlengkapan Umum (untuk looting & drop manajemen tas)
        {301, "First Aid Kit", "Medical", 10, "Medical"},
        {302, "Medkit", "Medical", 20, "Medical"},
        {303, "Painkiller", "Medical", 10, "Medical"},
        {304, "Bandage", "Medical", 2, "Medical"},

        // Ammunition
        {401, "Ammo 5.56mm (90x)", "Ammo", 20, "Ammo"},
        {402, "Ammo 7.62mm (60x)", "Ammo", 20, "Ammo"}
    };

    int count = sizeof(items) / sizeof(items[0]);
    for (int i = 0; i < count; i++) {
        addressGround node = allocateGroundNode(items[i]);
        insertGroundLast(G, node);
    }
}
