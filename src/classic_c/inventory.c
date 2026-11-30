#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initPlayer(Player *P, const char name[]) {
    if (!P) return;
    strncpy(P->playerName, name, sizeof(P->playerName) - 1);
    P->playerName[sizeof(P->playerName) - 1] = '\0';
    P->backpackLevel = 2;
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

boolean LootItem(Player *P, ListGround *G, int idItem) {
    if (!P || !G) return false;

    addressGround nodeTarget = searchGroundItem(*G, idItem);
    if (nodeTarget == NULL) {
        printf(">> [GAGAL] Item tidak ditemukan di area sekitar!\n");
        return false;
    }

    if (strcmp(nodeTarget->info.kategori, "Weapon") == 0 && P->equippedWeapons.weaponCount < 2) {
        Item itemWep = nodeTarget->info;
        deleteGroundNode(G, nodeTarget);
        deallocateGroundNode(nodeTarget);

        addressWeapon newWeapon = allocateWeaponNode(itemWep);
        insertWeaponLast(&(P->equippedWeapons), newWeapon);
        printf(">> [SUKSES] Senjata %s berhasil diambil dan di-equip ke slot senjata!\n", itemWep.namaItem);
        return true;
    }

    printf(">> Memeriksa kapasitas beban tas... (Bobot item: %d | Sisa ruang: %d)\n",
           nodeTarget->info.weight, P->maxWeight - P->currentWeight);

    if (P->currentWeight + nodeTarget->info.weight > P->maxWeight) {
        printf(">> [GAGAL] Kapasitas tas tidak mencukupi! Looting dibatalkan.\n");
        return false;
    }

    Item itemInfo = nodeTarget->info;
    deleteGroundNode(G, nodeTarget);
    insertGroundLast(&(P->bagItems), nodeTarget);
    P->currentWeight += itemInfo.weight;

    printf(">> [SUKSES] %s berhasil diambil! Beban tas sekarang: %d/%d.\n",
           itemInfo.namaItem, P->currentWeight, P->maxWeight);
    return true;
}

boolean EquipAttachment(Player *P, int idWeapon, int idAttachmentItem) {
    if (!P) return false;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    addressGround itemModNode = searchGroundItem(P->bagItems, idAttachmentItem);

    if (wepNode == NULL || itemModNode == NULL) {
        printf(">> [GAGAL] Senjata atau Attachment tidak valid!\n");
        return false;
    }

    char targetSlot[20];
    strncpy(targetSlot, itemModNode->info.subType, sizeof(targetSlot) - 1);
    targetSlot[sizeof(targetSlot) - 1] = '\0';
    if (strlen(targetSlot) == 0) strncpy(targetSlot, "Scope", sizeof(targetSlot) - 1);

    // Cek apakah slot sudah terisi
    addressAttachment childIter = wepNode->childMods;
    boolean slotSudahAda = false;
    while (childIter != NULL && !slotSudahAda) {
        if (strcmp(childIter->slotType, targetSlot) == 0) {
            slotSudahAda = true;
        }
        childIter = childIter->next;
    }

    if (slotSudahAda) {
        printf(">> [GAGAL] Slot [%s] sudah terisi pada %s!\n", targetSlot, wepNode->info.namaItem);
        return false;
    }

    Item modInfo = itemModNode->info;
    deleteGroundNode(&(P->bagItems), itemModNode);
    P->currentWeight -= modInfo.weight;
    deallocateGroundNode(itemModNode);

    addressAttachment nodeAnakBaru = allocateAttachmentNode(modInfo, targetSlot);
    insertAttachmentChild(wepNode, nodeAnakBaru);

    printf(">> [SUKSES] Attachment %s berhasil dipasang pada %s!\n",
           modInfo.namaItem, wepNode->info.namaItem);
    return true;
}

boolean UnequipAttachment(Player *P, ListGround *G, int idWeapon, const char slot[]) {
    if (!P) return false;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    if (wepNode == NULL) {
        printf(">> [GAGAL] Senjata tidak ditemukan!\n");
        return false;
    }

    addressAttachment detachedMod = NULL;
    if (!deleteAttachmentChild(wepNode, slot, &detachedMod) || detachedMod == NULL) {
        printf(">> [GAGAL] Slot [%s] kosong pada senjata ini!\n", slot);
        return false;
    }

    Item modItem = detachedMod->info;
    deallocateAttachmentNode(detachedMod);

    if (P->currentWeight + modItem.weight <= P->maxWeight) {
        addressGround newBagNode = allocateGroundNode(modItem);
        insertGroundLast(&(P->bagItems), newBagNode);
        P->currentWeight += modItem.weight;
        printf(">> [SUKSES] %s dicopot dan dimasukkan kembali ke tas.\n", modItem.namaItem);
    } else {
        if (G != NULL) {
            addressGround newGroundNode = allocateGroundNode(modItem);
            insertGroundLast(G, newGroundNode);
            printf(">> [PERINGATAN] Tas penuh! %s terjatuh ke tanah.\n", modItem.namaItem);
        }
    }
    return true;
}

boolean DropItemToGround(Player *P, ListGround *G, int idItem) {
    if (!P || !G) return false;

    addressGround nodeTarget = searchGroundItem(P->bagItems, idItem);
    if (nodeTarget == NULL) {
        printf(">> [GAGAL] Item tidak ditemukan di dalam tas!\n");
        return false;
    }

    Item droppedItem = nodeTarget->info;
    deleteGroundNode(&(P->bagItems), nodeTarget);
    insertGroundLast(G, nodeTarget);
    P->currentWeight -= droppedItem.weight;
    if (P->currentWeight < 0) P->currentWeight = 0;

    printf(">> [SUKSES] %s dibuang ke tanah. Beban tas: %d/%d.\n",
           droppedItem.namaItem, P->currentWeight, P->maxWeight);
    return true;
}

void UnequipWeaponCascade(Player *P, ListGround *G, int idWeapon) {
    if (!P || !G) return;

    addressWeapon wepNode = searchWeapon(P->equippedWeapons, idWeapon);
    if (wepNode == NULL) {
        printf(">> [GAGAL] Senjata tidak ditemukan!\n");
        return;
    }

    // Cascade copot seluruh child
    addressAttachment currMod = wepNode->childMods;
    int count = 0;
    while (currMod != NULL) {
        addressAttachment nextMod = currMod->next;
        Item modItem = currMod->info;
        count++;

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

    Item wepItem = wepNode->info;
    deleteWeaponNode(&(P->equippedWeapons), wepNode);
    free(wepNode);

    addressGround groundWep = allocateGroundNode(wepItem);
    insertGroundLast(G, groundWep);

    printf(">> [CASCADE] Senjata %s beserta %d attachment berhasil dilepas ke tanah!\n",
           wepItem.namaItem, count);
}
