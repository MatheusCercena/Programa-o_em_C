//
// Created by user01 on 03/07/2026.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DB.h"

void inspecionar_arquivo() {
    FILE* db = fopen("data.db", "rb");
    if (db == NULL) {
        printf("\n--- data.db file do not exist yet ---\n");
        return;
    }

    Header h;
    if (fread(&h, sizeof(Header), 1, db) == 1) {
        printf("\n======= FILE INSPECTION =======\n");
        printf("Header -> Next ID: %d\n", h.nextId);
        printf("-------------------------------------------\n");
    }

    Register reg;
    int indice = 0;
    while (fread(&reg, sizeof(Register), 1, db) == 1) {
        printf("[%d] ID: %d | Status: %s | Text: %s\n",
               indice,
               reg.id,
               (reg.status == ACTIVE) ? "ACTIVE" : "DELETED",
               reg.name);
        indice++;
    }
    printf("===========================================\n\n");
    fclose(db);
}

int main() {
    printf("1. Initializing database...\n");

    if (initializeDB() != SUCCESS) {
        printf("Error initializing database.\n");
        return 1;
    }

    inspecionar_arquivo();

    printf("2. Inserting 3 test registers...\n");
    insert("First Register");
    insert("Second Register");
    insert("Third Register");

    inspecionar_arquivo();

    printf("3. Deleting second register (index 1)...\n");
    DB_Status deletition = deleteById(1);
    if (deletition != SUCCESS) {
        printf("Error deleting register of index 1.\n");
    }

    inspecionar_arquivo();

    printf("4. Inserting one new register (should enter at deleted register's place)...\n");
    insert("Substituted text");

    inspecionar_arquivo();

    DB_Status found = findById(1);
    if (found == SUCCESS) {
        printf("ID 2 found\n");
    } else {
        printf("ID 2 not found\n");
    }

    DB_Status foundName = findByName("Third Register");
    if (foundName == SUCCESS) {
        printf("Name Third Register found\n");
    } else {
        printf("Name Third Register not found\n");
    }

    printf("Deleting ID 2.\n");
    deleteById(2);

    inspecionar_arquivo();

    printf("Updating ID 5\n");

    Register* reg = malloc(sizeof(Register));
    reg->id=5;
    memset(reg->name, 0, sizeof(reg->name));
    strncpy(reg->name, "Teste", sizeof(reg->name) - 1);
    update(reg);

    free(reg);

    inspecionar_arquivo();

    return 0;
}