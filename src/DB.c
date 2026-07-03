//
// Created by user01 on 26/06/2026.
//

#include "DB.h"

#include <stdio.h>
#include <string.h>
#include <stddef.h>

Header header;
const char* DB_NAME = "data.db";

DB_Status initializeDB() {
    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) {
        db = fopen(DB_NAME, "wb+");
        if (db == NULL) return ERROR_OPENING_DB;
        header.nextId = 0;
        if (fwrite(&header, sizeof(Header), 1, db) != 1) return ERROR_WRITING_DB;
    } else {
        if (fread(&header, sizeof(Header), 1, db) != 1) return ERROR_READING_DB;
    }
    fclose(db);
    return SUCCESS;
}

void setPositionToInsert(FILE* db) {
    Register currRegister;
    fseek(db,sizeof(Header), SEEK_SET);

    while (fread(&currRegister, sizeof(Register), 1, db) == 1) {
        if (currRegister.status == DELETED) {
            fseek(db,-(long)sizeof(Register), SEEK_CUR);
            break;
        }
    }
}

DB_Status insert(const char* string) {
    Register newRegister;
    newRegister.id = header.nextId;
    header.nextId++;
    memset(newRegister.name, 0, sizeof(newRegister.name));
    strncpy(newRegister.name, string, sizeof(newRegister.name) - 1);
    newRegister.status = ACTIVE;

    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) return ERROR_OPENING_DB;

    setPositionToInsert(db);
    if (fwrite(&newRegister, sizeof(Register), 1, db) != 1) {
        fclose(db);
        return ERROR_WRITING_DB;
    }

    fseek(db, 0, SEEK_SET);
    if (fwrite(&header, sizeof(Header), 1, db) != 1) {
        fclose(db);
        return ERROR_WRITING_HEADER;
    }

    fclose(db);
    return SUCCESS;
}

DB_Status findById(const int id) {
    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) return ERROR_OPENING_DB;

    Register currRegister;
    fseek(db,sizeof(Header), SEEK_SET);

    while (fread(&currRegister, sizeof(Register), 1, db) == 1) {
        if (currRegister.id == id) {
            fseek(db,-(long)sizeof(Register), SEEK_CUR);
            return SUCCESS;
        }
    }

    return NOT_FOUND;
}

DB_Status setPointerById(FILE* db, const int id) {

    Register currRegister;
    fseek(db,sizeof(Header), SEEK_SET);

    while (fread(&currRegister, sizeof(Register), 1, db) == 1) {
        if (currRegister.id == id) {
            fseek(db,-(long)sizeof(Register), SEEK_CUR);
            return SUCCESS;
        }
    }

    return NOT_FOUND;
}

DB_Status findByName(const char name[]) {
    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) return ERROR_OPENING_DB;

    Register currRegister;
    fseek(db,sizeof(Header), SEEK_SET);

    while (fread(&currRegister, sizeof(Register), 1, db) == 1) {
        if (strcmp(currRegister.name, name) == 0) {
            fseek(db,-(long)sizeof(Register), SEEK_CUR);
            return SUCCESS;
        }
    }

    return NOT_FOUND;
}

DB_Status deleteById(const int id) {
    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) return ERROR_OPENING_DB;

    Register reg;
    reg.status = DELETED;

    if (setPointerById(db, id) != SUCCESS) goto ERROR_DELETING_REGISTER;

    if (fwrite(&reg, sizeof(Register), 1, db) != 1) goto ERROR_DELETING_REGISTER;

    fclose(db);
    return SUCCESS;

    ERROR_DELETING_REGISTER:

    fclose(db);
    return ERROR_DELETING_REGISTER;
}

DB_Status update(const Register* reg) {
    FILE* db = fopen(DB_NAME, "rb+");
    if (db == NULL) return ERROR_OPENING_DB;

    if (setPointerById(db, reg->id) != SUCCESS) {
        fclose(db);
        return NOT_FOUND;
    }

    if (fwrite(reg, sizeof(Register), 1, db) != 1) {
        fclose(db);
        return ERROR_WRITING_DB;
    }

    return SUCCESS;
}
