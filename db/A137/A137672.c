/*
 * A137672  Number of ones in binary representation of A137671(n).
 * https://oeis.org/A137672
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000120(A137671(n)); A137671: b(1) = 1, b(n+1) = #{ i <=
 *            n : popcount(b(i)) = popcount(b(n)) } (iterated, tracking counts
 *            per popcount)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static unsigned char *pc_cache = NULL;
static size_t pc_len = 0;
static size_t pc_cap = 0;
static uint64_t pc_freq[65];

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (pc_len == 0) {
        pc_cap = 1024;
        pc_cache = (unsigned char *)malloc(pc_cap);
        pc_cache[0] = 1;
        pc_len = 1;
        for (int i = 0; i < 65; i++) pc_freq[i] = 0;
        pc_freq[1] = 1;
    }
    while (pc_len < (size_t)n) {
        uint64_t next = pc_freq[pc_cache[pc_len - 1]];
        if (pc_len == pc_cap) {
            pc_cap *= 2;
            pc_cache = (unsigned char *)realloc(pc_cache, pc_cap);
        }
        unsigned p = (unsigned)__builtin_popcountll(next);
        pc_cache[pc_len++] = (unsigned char)p;
        pc_freq[p]++;
    }
    return (seq_t)pc_cache[(size_t)n - 1];
}
