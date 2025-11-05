#include <stdio.h>
#include <string.h>

/* Simple character stuffing: flag='F', escape='E' - insert escape before flag/escape */
void char_stuff(const char *data, char flag, char esc, char *out) {
    const char *p = data; char *q = out;
    while (*p) {
        if (*p == flag || *p == esc) { *q++ = esc; *q++ = *p; }
        else *q++ = *p;
        p++;
    }
    *q = '\0';
}

/* Bit stuffing: insert '0' after five consecutive '1's */
void bit_stuff(const char *bits, char *out) {
    int count = 0; const char *p = bits; char *q = out;
    while (*p) {
        *q++ = *p;
        if (*p == '1') { count++; if (count == 5) { *q++ = '0'; count = 0; } }
        else count = 0;
        p++;
    }
    *q = '\0';
}

int main(void) {
    char data[512], out[1024];
    printf("Enter data string (for char stuffing): ");
    if (!fgets(data, sizeof(data), stdin)) return 0;
    data[strcspn(data, "\n")] = 0;
    char flag = 'F', esc = 'E';
    char_stuff(data, flag, esc, out);
    printf("Char-stuffed (flag=%c esc=%c): %s\n", flag, esc, out);

    char bits[1024], bout[2048];
    printf("Enter bit string (like 011111101... ) for bit stuffing: ");
    if (!fgets(bits, sizeof(bits), stdin)) return 0;
    bits[strcspn(bits, "\n")] = 0;
    bit_stuff(bits, bout);
    printf("Bit-stuffed: %s\n", bout);
    return 0;
}
