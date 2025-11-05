#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Compute 16-bit one's complement checksum for bytes */
uint16_t ones_complement_checksum(const uint8_t *data, size_t len) {
    uint32_t sum = 0;
    for (size_t i=0;i+1<len;i+=2) {
        uint16_t word = (data[i] << 8) | data[i+1];
        sum += word;
        if (sum & 0x10000) sum = (sum & 0xFFFF) + 1;
    }
    if (len % 2) {
        uint16_t word = (data[len-1] << 8);
        sum += word;
        if (sum & 0x10000) sum = (sum & 0xFFFF) + 1;
    }
    return (uint16_t)~sum;
}

int main(void) {
    char s[1024];
    printf("Enter data (string) to compute checksum: ");
    if (!fgets(s,sizeof(s),stdin)) return 0;
    size_t len = strcspn(s, "\n");
    uint16_t cs = ones_complement_checksum((uint8_t*)s, len);
    printf("One's-complement 16-bit checksum: 0x%04X\n", cs);
    return 0;
}
