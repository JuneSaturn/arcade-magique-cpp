/*---------------------------------------------------------------------------------------------

    L     '    AA    RRRRR    CCCCC    AA    DDDDD   EEEEEE
    L         A  A   R    R  C        A  A   D    D  E
    L        AAAAAA  RRRRR   C       AAAAAA  D    D  EEEEE
    L        A    A  R    R  C       A    A  D    D  E
    LLLLLL   A    A  R    R   CCCCC  A    A  DDDDD   EEEEEE

    MM   MM    AA     GGGGG    III    QQQQ   U    U  EEEEEE
    MM   MM   A  A   G          I    Q    Q  U    U  E
    M M M M  AAAAAA  G  GGG     I    Q  Q Q  U    U  EEEEE
    M  M  M  A    A  G    G     I    Q   QQ  U    U  E
    M     M  A    A   GGGGG    III    QQQ QQ  UUUU   EEEEEE

     CCCCC    OOOO   RRRRR   EEEEEE
    C        O    O  R    R  E
    C        O    O  RRRRR   EEEEE
    C        O    O  R   R   E
     CCCCC    OOOO   R    R  EEEEEE
    
    MAGIC ARCADE CORE (SAVE AND LOAD): COLORFUL CONSOLE EDITION
    Prototype Version
    
    Modified on December 31, 2026
    by June Sugg

---------------------------------------------------------------------------------------------*/

// Include the required headers
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include "../../../locales/locale.h"

#include "save.h"

void login(User *user) {
    printf("\n%s\n", locale_get(locale, LAM_MAGPASS_ACCESS));

    // File pointer
    FILE* fp = NULL;

    // Try to open the save file
    fp = fopen("savedata.dat", "rb");

    // Check if the file failed to open
    if (fp == NULL) {
        printf("\n%s\n", locale_get(locale, LAM_MAGPASS_ACCESS_FAILED_SEARCH));
    }
    else {
        int username_len = 0;
        bool ok = false;

        // Read the name length first and check that it makes sense (1-100)
        if (fread(&username_len, sizeof(int), 1, fp) == 1 &&
            username_len > 0 && username_len <= 100) {

            if (user -> name != NULL && fread(&user -> name, sizeof(char), username_len, fp) == (size_t)username_len && fread(&user -> id, sizeof(int), 1, fp) == 1) {
                user -> name[username_len - 1] = '\0'; // Guarantee a terminator even if the file is corrupted
                ok = true;
            }
        }

        // Close the file stream
        fclose(fp);
        fp = NULL;

        if (ok) {
            printf("\n[SYSTEM] Save data loaded. Welcome, %s.\n", user -> name);
            return;
        }

        // If reading failed
        printf("\n\aYou should create a new save data.\n");

    }

    // 1. Name input
    if (user -> name == NULL) {
        printf("[SYSTEM] Memory allocation failed.\n");
        return;
    }

    printf("\n%s", locale_get(locale, LAM_MAGPASS_ISSUE_NAME));
    printf("\n: ");
    if (fgets(user -> name, 100, stdin) == NULL) {
        strcpy(user -> name, "Player");
    }
    else {
        size_t len = strlen(user -> name);
        if (len > 0 && user -> name[len - 1] == '\n') {
            user -> name[len - 1] = '\0'; // fgets keeps the newline, so remove it
        }
        else {
            // Input longer than 99 bytes: discard the rest of the line
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
        }
    }

    // Only Enter was pressed
    if (user -> name[0] == '\0') {
        strcpy(user -> name, "Player");
    }

    printf("NAME: %s\n", user -> name);

    // 2. Symbol selection
    user -> avatar_id = 1;

    // 3. ID allocation
    user -> id = 12345678;

    // 4. Save to file
    fp = fopen("savedata.dat", "wb");
    if (fp == NULL) {
        printf("\n%s\n", locale_get(locale, LAM_MAGPASS_ISSUE_FAILED));
        return; // The name is still kept for this session
    }

    int username_len = (int)strlen(user -> name) + 1; // Including '\0'
    fwrite(&username_len, sizeof(int), 1, fp);
    fwrite(user -> name, sizeof(char), username_len, fp);
    fwrite(&user -> id, sizeof(int), 1, fp);

    fclose(fp);
    fp = NULL;
    // Do not free user -> name here; it is freed once at the end of main
}

void save_record_as_text(const char *contents, SaveFormat format) {
    // File pointer
    FILE* fp = NULL;

    // Get the current local time
    time_t timer = time(NULL);
    struct tm* t = localtime(&timer);

    // Build the file name from the time
    char stamp[32];
    char filename[100];
    const char *ext = (format == FORMAT_MARKDOWN) ? "md" : "txt";
    strftime(filename, sizeof(filename), "%Y-%m-%d_%H%M%S", t);
    snprintf(filename, sizeof(filename), "%s.%s", stamp, ext);

    // Open the file in write ("w") mode
    fp = fopen(filename, "w");

    // If the file stream is NULL
    if (fp == NULL) {
        printf("%s\n", locale_get(locale, LAM_MAGPASS_ACCESS_FAILED_JAMMED));
    }
    // Otherwise, write the file
    else {
        fprintf(fp, "%s", contents);

        // Close the file
        fclose(fp);
    }
}