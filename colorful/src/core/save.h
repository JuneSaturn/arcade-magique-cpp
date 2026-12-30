#pragma once

#define NAME_MAX_LEN 100

// File pointer
FILE* fp = NULL;

// Display language
Locale locale = EN_US;

// User struct (temporary)
typedef struct User {
    char name[NAME_MAX_LEN];
    uint32_t id;
    uint16_t avatar_id;
} User;

void login(User *user);