#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Generic CRC by bitwise division for polynomial poly (msb-aligned), width bits */
uint32_t compute_crc(const uint8_t *data, size_t bits_len, uint32_t poly, int width) {
    uint32_t reg = 0;
    for (size_t i=0;i<bits_len;i++) {
        int bit = (data[i/8] >> (7 - (i%8))) & 1;
        reg = (reg << 1) | bit;
        if (reg & (1u << width)) reg ^= poly;
    }
    for (int i=0;i<width;i++) {
        reg <<= 1;
        if (reg & (1u << width)) reg ^= poly;
    }
    return reg & ((1u<<width)-1);
}

/* helper to read bitstring like "1101..." into bytes */
size_t bits_to_bytes(const char *bits, uint8_t *out) {
    size_t n = strlen(bits);
    memset(out,0,(n+7)/8);
    for(size_t i=0;i<n;i++){
        if(bits[i]=='1') out[i/8] |= (1 << (7 - (i%8)));
    }
    return n;
}

int main(void){
    char s[4096]; printf("Enter bitstring (e.g. 1101001...): ");
    if(!fgets(s,sizeof(s),stdin)) return 0;
    s[strcspn(s,"\n")] = 0;
    uint8_t data[512]; size_t bits = bits_to_bytes(s, data);
    // CRC-12 polynomial (x^12 + x^11 + x^3 + x^2 + x + 1) = 0x80F? using conventional representation (example)
    uint32_t crc12 = compute_crc(data, bits, 0x80F, 12);
    uint32_t crc16 = compute_crc(data, bits, 0x1021, 16);
    uint32_t crcccitt = compute_crc(data, bits, 0x1021, 16); // same poly; variants differ initial/reg/refin
    printf("CRC-12 (12-bit): 0x%X\n", crc12);
    printf("CRC-16 (IBM/CCITT variant): 0x%X\n", crc16);
    printf("CRC-CCITT (example poly): 0x%X\n", crcccitt);
    return 0;
}
