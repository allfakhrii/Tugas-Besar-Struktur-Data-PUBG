#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boolean.h"
#include "item.h"
#include "ground_list.h"
#include "weapon_mll.h"
#include "inventory.h"
#include "ui.h"

static void populateDefaultItems(ListGround *G) {
    Item items[] = {
        {101, "M416", "Weapon", 40, "AR"},
        {102, "Kar98k", "Weapon", 45, "SR"},
        {103, "Beryl M762", "Weapon", 42, "AR"},
        {201, "Compensator AR", "Attachment", 10, "Muzzle"},
        {202, "4x ACOG Scope", "Attachment", 15, "Scope"},
        {203, "Ext. Quickdraw Mag AR", "Attachment", 15, "Magazine"},
        {204, "Vertical Foregrip", "Attachment", 10, "Grip"},
        {205, "8x CQBSS Scope", "Attachment", 20, "Scope"},
        {301, "First Aid Kit", "Medical", 10, "Medical"},
        {302, "Medkit", "Medical", 20, "Medical"},
        {303, "Painkiller", "Medical", 10, "Medical"},
        {304, "Bandage", "Medical", 2, "Medical"},
        {401, "Ammo 5.56mm (90x)", "Ammo", 20, "Ammo"},
        {402, "Ammo 7.62mm (60x)", "Ammo", 20, "Ammo"}
    };

    int count = sizeof(items) / sizeof(items[0]);
    for (int i = 0; i < count; i++) {
        addressGround node = allocateGroundNode(items[i]);
        insertGroundLast(G, node);
    }
}

int main() {
    Player P;
    ListGround G;

    initPlayer(&P, "Survivor_01");
    createListGround(&G);
    populateDefaultItems(&G);

    // Setup state awal sesuai Halaman 16 PDF
    LootItem(&P, &G, 101); // Equip M416
    LootItem(&P, &G, 102); // Equip Kar98k
    LootItem(&P, &G, 201); // Compensator ke tas
    LootItem(&P, &G, 202); // 4x Scope ke tas
    LootItem(&P, &G, 203); // Ext Mag ke tas
    EquipAttachment(&P, 101, 201); // Pasang Compensator
    EquipAttachment(&P, 101, 202); // Pasang 4x Scope
    EquipAttachment(&P, 101, 203); // Pasang Ext Mag
    LootItem(&P, &G, 401); // Ammo 5.56
    LootItem(&P, &G, 301); // First Aid Kit

    int pilihan = -1;
    while (pilihan != 0) {
        displayDashboard(P, G);

        printf("PILIHAN AKSI:\n");
        printf(" 1. Jelajahi & Lihat Item Sekitar (Ground Loot)\n");
        printf(" 2. Ambil Barang dari Lantai (Loot Item)\n");
        printf(" 3. Pasang Attachment ke Senjata (Equip Mod)\n");
        printf(" 4. Lepas Attachment dari Senjata (Unequip Mod)\n");
        printf(" 5. Buang Barang ke Lantai (Drop Item)\n");
        printf(" 6. Lepas Senjata Beserta Mod (Unequip Weapon Cascade)\n");
        printf(" 0. Keluar Permainan\n");
        printf("--------------------------------------------------------------------------------\n");
        printf("Pilihan Anda: ");

        if (scanf("%d", &pilihan) != 1) {
            while (getchar() != '\n');
            printf("Input tidak valid!\n");
            continue;
        }

        if (pilihan == 1) {
            printf("\n--- DAFTAR GROUND LOOT DI LANTAI SEKITAR ---\n");
            printGroundList(G);
            printf("Tekan Enter untuk melanjutkan...");
            while (getchar() != '\n');
            getchar();
        } else if (pilihan == 2) {
            int idTarget;
            printf("Masukkan ID Item yang ingin di-loot: ");
            scanf("%d", &idTarget);
            LootItem(&P, &G, idTarget);
        } else if (pilihan == 3) {
            int idWep, idMod;
            printf("Masukkan ID Senjata target (misal 101 untuk M416): ");
            scanf("%d", &idWep);
            printf("Masukkan ID Attachment dari tas (misal 204 untuk Grip): ");
            scanf("%d", &idMod);
            EquipAttachment(&P, idWep, idMod);
        } else if (pilihan == 4) {
            int idWep;
            char slot[20];
            printf("Masukkan ID Senjata target: ");
            scanf("%d", &idWep);
            printf("Masukkan Tipe Slot yang ingin dilepas (Scope/Muzzle/Magazine/Grip): ");
            scanf("%19s", slot);
            UnequipAttachment(&P, &G, idWep, slot);
        } else if (pilihan == 5) {
            int idDrop;
            printf("Masukkan ID Item di tas yang ingin dibuang ke tanah: ");
            scanf("%d", &idDrop);
            DropItemToGround(&P, &G, idDrop);
        } else if (pilihan == 6) {
            int idWep;
            printf("Masukkan ID Senjata yang ingin dilepas (Cascade): ");
            scanf("%d", &idWep);
            UnequipWeaponCascade(&P, &G, idWep);
        } else if (pilihan == 0) {
            printf("Terima kasih telah bermain PUBG Battleground Inventory Manager!\n");
        } else {
            printf("Pilihan tidak valid!\n");
        }
    }

    return 0;
}
