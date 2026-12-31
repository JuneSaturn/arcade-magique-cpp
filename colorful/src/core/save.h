#pragma once

#define NAME_MAX_LEN 100

extern Locale locale;

// User struct (temporary)
typedef struct User {
    char name[NAME_MAX_LEN];
    uint32_t id;
    uint16_t avatar_id;
} User;

// File formats
typedef enum {
    FORMAT_TXT, FORMAT_MARKDOWN
} SaveFormat;

void login(User *user);

void save_record_as_text(const char *contents, SaveFormat format);