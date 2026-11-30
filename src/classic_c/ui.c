#include "ui.h"
#include <stdio.h>
#include <string.h>

#define ANSI_RESET   "\033[0m"
#define ANSI_YELLOW  "\033[1;33m"
#define ANSI_GREEN   "\033[1;32m"
#define ANSI_RED     "\033[1;31m"
#define ANSI_CYAN    "\033[1;36m"
#define ANSI_BLUE    "\033[1;34m"
#define ANSI_BOLD    "\033[1m"

static void renderBar(int val, int maxVal, int width, const char* activeColor) {
    if (maxVal <= 0) maxVal = 100;
    int filled = (val * width) / maxVal;
    if (filled > width) filled = width;
    if (filled < 0) filled = 0;

    printf("%s[", activeColor);
    for (int i = 0; i < filled; i++) {
        printf("█");
    }
    printf("%s", ANSI_RESET);
    for (int i = filled; i < width; i++) {
        printf("░");
    }
    printf("] ");
}

void displayDashboard(Player P, ListGround G) {
    printf("\n%s================================================================================%s\n", ANSI_YELLOW, ANSI_RESET);
    printf("%s                    PUBG BATTLEGROUND: INVENTORY MANAGER                        %s\n", ANSI_BOLD, ANSI_RESET);
    printf("%s================================================================================%s\n", ANSI_YELLOW, ANSI_RESET);

    // Baris Player & Backpack/Weight
    const char *bagName = "Level 0 Polos";
    if (P.backpackLevel == 1) bagName = "Level 1 Basic";
    else if (P.backpackLevel == 2) bagName = "Level 2 Military";
    else if (P.backpackLevel == 3) bagName = "Level 3 Tactical";

    printf("PLAYER: %-19s | BAG : %s\n", P.playerName, bagName);
    printf("BEBAN : ");
    const char *wtColor = (P.currentWeight > P.maxWeight * 0.85) ? ANSI_RED : ANSI_CYAN;
    renderBar(P.currentWeight, P.maxWeight, 20, wtColor);
    printf(" %3d/%3d WT (Sisa: %d WT)\n", P.currentWeight, P.maxWeight, P.maxWeight - P.currentWeight);

    printf("--------------------------------------------------------------------------------\n");
    printf("%s[ SENJATA TERPASANG - MULTI LINKED LIST ]%s\n", ANSI_YELLOW, ANSI_RESET);
    printWeaponMLL(P.equippedWeapons);

    printf("--------------------------------------------------------------------------------\n");
    printf("%s[ ISI TAS RANSEL - DOUBLY LINKED LIST ]%s (Total Item: %d)\n", ANSI_YELLOW, ANSI_RESET, P.bagItems.totalCount);
    printGroundList(P.bagItems);

    displayMemoryTracer(P, G);
}

void displayMemoryTracer(Player P, ListGround G) {
    printf("%s=========================== LIVE MEMORY TRACER =================================%s\n", ANSI_CYAN, ANSI_RESET);
    
    // 1. Tracer DLL Ground
    printf(" %s[DLL Ground Loot]%s\n", ANSI_YELLOW, ANSI_RESET);
    if (G.first == NULL) {
        printf("  NULL\n");
    } else {
        printf("  NULL <== ");
        addressGround g = G.first;
        int count = 0;
        while (g != NULL && count < 3) {
            printf("[%p: %.10s]", (void*)g, g->info.namaItem);
            if (g->next != NULL && count < 2) printf(" <===> ");
            g = g->next;
            count++;
        }
        if (g != NULL) printf(" <===> ... (+%d)", G.totalCount - count);
        printf(" ==> NULL\n");
    }

    // 2. Tracer MLL Weapons
    printf(" %s[MLL Weapon Hierarchy]%s\n", ANSI_YELLOW, ANSI_RESET);
    if (P.equippedWeapons.first == NULL) {
        printf("  NULL\n");
    } else {
        addressWeapon w = P.equippedWeapons.first;
        while (w != NULL) {
            printf("  [Parent: %p (%.10s)]", (void*)w, w->info.namaItem);
            addressAttachment a = w->childMods;
            while (a != NULL) {
                printf(" ──► [Child: %p (%.6s)]", (void*)a, a->slotType);
                a = a->next;
            }
            printf(" ──► NULL\n");
            if (w->next != NULL) {
                printf("         │\n         ▼\n");
            }
            w = w->next;
        }
    }
    printf("%s================================================================================%s\n", ANSI_CYAN, ANSI_RESET);
}
