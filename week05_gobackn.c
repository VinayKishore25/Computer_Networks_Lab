#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int N = 8; // sequence space
    int window_size = 4;
    int total_frames = 12;
    int base = 0, next = 0;
    srand((unsigned)time(NULL));
    printf("Simulating Go-Back-N: total_frames=%d window=%d\n", total_frames, window_size);
    while (base < total_frames) {
        // send frames while next < base+window and next < total_frames
        while (next < base + window_size && next < total_frames) {
            printf("Sender: Sent frame %d\n", next);
            next++;
        }
        // simulate ACK or loss: choose random acked upto k
        int success = rand() % 100;
        if (success < 80) { // 80% chance that cumulative ACK arrives
            int ack = base + (rand() % (next - base)) + 1;
            if (ack > next) ack = next;
            printf("Receiver: ACK %d (cumulative)\n", ack-1);
            base = ack;
        } else {
            // loss: no ack, sender times out and retransmits from base
            printf("Timeout: No ACK received. Sender will retransmit from %d\n", base);
            next = base; // retransmit
        }
    }
    printf("All frames transmitted and acknowledged.\n");
    return 0;
}
