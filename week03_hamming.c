#include <stdio.h>
#include <stdlib.h>

/* Hamming(7,4): d3 d2 d1 d0 -> code bits p2 p1 d3 p0 d2 d1 d0 (positions 1..7) */
void gen_hamming7(const int data[4], int code[7]) {
    int d0=data[3], d1=data[2], d2=data[1], d3=data[0];
    int p0 = (d0 + d1 + d3) % 2; // parity for positions with LSB bit 1
    int p1 = (d0 + d2 + d3) % 2;
    int p2 = (d1 + d2 + d3) % 2;
    code[0]=p2; code[1]=p1; code[2]=d3; code[3]=p0; code[4]=d2; code[5]=d1; code[6]=d0;
}

int syndrome(const int r[7]) {
    int s0 = (r[3]^r[2]^r[5]^r[6])&1;
    int s1 = (r[1]^r[2]^r[4]^r[6])&1;
    int s2 = (r[0]^r[2]^r[4]^r[5])&1;
    return s2<<2 | s1<<1 | s0;
}

int main(void) {
    int data[4];
    printf("Enter 4 data bits separated by space (d3 d2 d1 d0): ");
    for(int i=0;i<4;i++) if(scanf("%d",&data[i])!=1) return 0;
    int code[7]; gen_hamming7(data, code);
    printf("Hamming(7,4) code bits: ");
    for(int i=0;i<7;i++) printf("%d", code[i]); printf("\n");
    // simulate single-bit error
    int r[7]; memcpy(r, code, sizeof(code));
    int pos; printf("Enter bit position (1-7) to flip for simulation (0 to skip): ");
    if(scanf("%d",&pos)!=1) return 0;
    if(pos>=1 && pos<=7) r[pos-1] ^= 1;
    printf("Received bits: ");
    for(int i=0;i<7;i++) printf("%d", r[i]); printf("\n");
    int syn = syndrome(r);
    if(syn==0) { printf("No error detected\n"); }
    else {
        printf("Syndrome=%d -> error at position %d\n", syn, syn);
        r[syn-1] ^= 1;
        printf("Corrected bits: ");
        for(int i=0;i<7;i++) printf("%d", r[i]); printf("\n");
    }
    return 0;
}
