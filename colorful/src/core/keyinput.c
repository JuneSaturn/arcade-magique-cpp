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
    
    MAGIC ARCADE CORE (KEYBOARD INPUT): COLORFUL CONSOLE EDITION
    Prototype Version
    
    Modified on December 31, 2026
    by June Sugg

---------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include "keyinput.h"

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#ifdef _WIN32
void key_init() {
    fflush(stdout);
}

// Unused on Windows
void key_end() {}

int key_get() {
    int c;
    if (!_kbhit()) return 0;
    c = _getch();
    if (c == 0 || c == 224) {
        switch (_getch()) { case 72: return 'U'; case 80: return 'D';
                            case 75: return 'L'; case 77: return 'R'; }
        return 0;
    }
    return c;
}
#else
static struct termios orig;

void key_init() {
    // Show any buffered text before waiting for input
    fflush(stdout);
    
    struct termios t;
    tcgetattr(0, &orig); t = orig;

    // Turn off ICANON and ECHO; keep ISIG on so Ctrl+C still works
    t.c_lflag &= ~(ICANON | ECHO);

    // Non-blocking: read() returns immediately even if no key is pressed
    t.c_cc[VMIN] = 0; t.c_cc[VTIME] = 0;

    // Apply the new settings
    tcsetattr(0, TCSANOW, &t);
}

void key_end() { 
    tcsetattr(0, TCSANOW, &orig);
}

int key_get() {
    unsigned char c, s[2];
    if (read(0, &c, 1) != 1) return 0;
    if (c == 27 && read(0, s, 2) == 2 && s[0] == '[') {
        switch (s[1]) { case 'A': return 'U'; case 'B': return 'D';
                        case 'D': return 'L'; case 'C': return 'R'; }
        return 0;
    }
    return c;
}
#endif