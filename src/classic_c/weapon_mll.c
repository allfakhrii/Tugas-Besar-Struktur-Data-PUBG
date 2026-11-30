#include "weapon_mll.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

boolean insertWeaponLast(ListWeapon *LW, addressWeapon W) {
    if (!LW || !W) return false;
    if (LW->weaponCount >= 2) return false;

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

boolean deleteWeaponNode(ListWeapon *LW, addressWeapon W) {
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

boolean insertAttachmentChild(addressWeapon W, addressAttachment A) {
    if (!W || !A) return false;

    // Cek apakah slot sudah terisi
    addressAttachment curr = W->childMods;
    while (curr != NULL) {
        if (strcmp(curr->slotType, A->slotType) == 0) {
            return false;
        }
        curr = curr->next;
    }

    A->next = W->childMods;
    W->childMods = A;

    return true;
}

boolean deleteAttachmentChild(addressWeapon W, const char slot[], addressAttachment *A) {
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

void printWeaponMLL(ListWeapon LW) {
    if (LW.first == NULL) {
        printf("  (Belum ada senjata terpasang)\n");
        return;
    }
    addressWeapon w = LW.first;
    int slot = 1;
    while (w != NULL) {
        printf(" [Slot %d] %s [%s] (ID: %d | Bobot: %d WT) [Ptr: %p]\n",
               slot++, w->info.namaItem, w->info.subType, w->info.idItem,
               w->info.weight, (void*)w);
        
        addressAttachment a = w->childMods;
        if (a == NULL) {
            printf("   └── (Belum ada attachment terpasang)\n");
        } else {
            while (a != NULL) {
                const char *prefix = (a->next == NULL) ? "   └──" : "   ├──";
                printf("%s [%-8s] : %-22s [Ptr: %p]\n",
                       prefix, a->slotType, a->info.namaItem, (void*)a);
                a = a->next;
            }
        }
        w = w->next;
    }
}
