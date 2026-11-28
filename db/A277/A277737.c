/*
 * A277737  Positions of 1's in A277735.
 * https://oeis.org/A277737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A277735, the fixed point of
 *            0->01, 1->20, 2->0
 * Range:     u8 n <= 75, u16 n <= 19372, u32 n <= 19513, u64 n <= 19513,
 *            u128 n <= 19513, big any n
 * Validated: full, pass, 19513 terms through n = 19513 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static unsigned char *A277737_w = NULL;
static size_t A277737_len = 0, A277737_cap = 0, A277737_gen = 0;
static uint64_t *A277737_pos = NULL;
static size_t A277737_cnt = 0, A277737_pcap = 0;

static void A277737_push(unsigned char c) {
    if (A277737_len == A277737_cap) {
        size_t nc = A277737_cap ? A277737_cap * 2 : 1024;
        A277737_w = (unsigned char *)realloc(A277737_w, nc);
        A277737_cap = nc;
    }
    A277737_w[A277737_len++] = c;
    if (c == 1) {
        if (A277737_cnt == A277737_pcap) {
            size_t nc = A277737_pcap ? A277737_pcap * 2 : 1024;
            A277737_pos = (uint64_t *)realloc(A277737_pos, nc * sizeof(uint64_t));
            A277737_pcap = nc;
        }
        A277737_pos[A277737_cnt++] = (uint64_t)A277737_len; /* 1-based */
    }
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (A277737_len == 0) {
        A277737_push(0);
        A277737_push(1);
        A277737_gen = 1;
    }
    while ((idx_t)A277737_cnt < n) {
        unsigned char c = A277737_w[A277737_gen++];
        if (c == 0) { A277737_push(0); A277737_push(1); }
        else if (c == 1) { A277737_push(2); A277737_push(0); }
        else { A277737_push(0); }
    }
    return (seq_t)A277737_pos[n - 1];
}
