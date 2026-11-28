/*
 * A025512  Index of n-th 2 in A022300.
 * https://oeis.org/A025512
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A022300, where A022300 is the
 *            1-2 sequence starting 1,1,2,1 whose term b(m) is the length of
 *            run m+2 (computed by generating A022300 and scanning)
 * Range:     u8 n <= 124, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A022300_s = NULL;
static size_t A022300_cap = 0, A022300_len = 0;
static uint64_t A022300_run = 1;
static uint64_t *A025512_pos = NULL;
static size_t A025512_pcap = 0, A025512_pcnt = 0;

static void A025512_push(unsigned char v)
{
    if (A022300_len == A022300_cap) {
        size_t nc = A022300_cap ? A022300_cap * 2 : 64;
        unsigned char *t = (unsigned char *)realloc(A022300_s, nc);
        if (!t) abort();
        A022300_s = t;
        A022300_cap = nc;
    }
    A022300_s[A022300_len++] = v;
    if (v == 2) {
        if (A025512_pcnt == A025512_pcap) {
            size_t nc = A025512_pcap ? A025512_pcap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(A025512_pos, nc * sizeof(uint64_t));
            if (!t) abort();
            A025512_pos = t;
            A025512_pcap = nc;
        }
        A025512_pos[A025512_pcnt++] = (uint64_t)A022300_len;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A025512_pcnt < (size_t)n) {
        uint64_t k = A022300_run;
        unsigned char val = (k & 1) ? 1 : 2;
        unsigned len;
        if (k == 1) len = 2;
        else if (k == 2) len = 1;
        else len = A022300_s[k - 3];
        for (unsigned i = 0; i < len; ++i) A025512_push(val);
        ++A022300_run;
    }
    return (seq_t)A025512_pos[(size_t)(n - 1)];
}
