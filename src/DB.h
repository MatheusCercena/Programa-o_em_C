//
// Created by user01 on 26/06/2026.
//

#ifndef PROGRAMACAO_EM_C_DB_H
#define PROGRAMACAO_EM_C_DB_H

typedef enum DB_Status {
    SUCCESS,
    ERROR_OPENING_DB,
    ERROR_READING_DB,
    ERROR_WRITING_DB,
    ERROR_WRITING_HEADER,
    ERROR_DELETING_REGISTER,
    ERROR_ALLOCATING_MEMORY,
    NOT_FOUND
} DB_Status;

typedef enum RegisterStatus {
    ACTIVE,
    DELETED
} RegisterStatus;

typedef struct Header {
    int nextId;
} Header;

typedef struct Register {
    RegisterStatus status;
    int id;
    char name[50];
} Register;

extern Header header;
extern const char* DB_NAME;

DB_Status initializeDB();
DB_Status insert(const char* string);
DB_Status deleteById(int id);
DB_Status findById(int id);
DB_Status findByName(const char name[]);
DB_Status update(const Register* reg);

#endif //PROGRAMACAO_EM_C_DB_H
