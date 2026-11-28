/*
 * A074498  Odd numbers which retain their relative position in A074368 (not
 *          disturbed in the rearrangement process).
 * https://oeis.org/A074498
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd k = 2p-1 such that A074368(p) = k, where A074368
 *            is the greedy sequence A074368(1)=1, A074368(m+1) = least unused
 *            odd x with A074368(m)+x+1 prime (search)
 * Range:     u8 n <= 13, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    static uint64_t *seq = (uint64_t *)NULL;
    static size_t seq_len = 0, seq_cap = 0;
    static unsigned char *used = (unsigned char *)NULL;
    static size_t used_cap = 0;
    static uint64_t *fixed = (uint64_t *)NULL;
    static size_t fixed_len = 0, fixed_cap = 0;
    static size_t low = 0;           /* lowest possibly-unused odd index */

    if (seq == NULL) {
        seq_cap = 1024;
        seq = (uint64_t *)malloc(seq_cap * sizeof(uint64_t));
        used_cap = 1024;
        used = (unsigned char *)calloc(used_cap, 1);
        fixed_cap = 64;
        fixed = (uint64_t *)malloc(fixed_cap * sizeof(uint64_t));
        seq[0] = 1;
        seq_len = 1;
        used[0] = 1;
        fixed[0] = 1;       /* position 1 holds 1 */
        fixed_len = 1;
    }

    while (fixed_len < (size_t)n) {
        uint64_t last = seq[seq_len - 1];
        while (low < used_cap && used[low]) low++;
        size_t idx = low;
        uint64_t cand;
        for (;;) {
            if (idx >= used_cap) {
                size_t nc = used_cap * 2;
                unsigned char *t = (unsigned char *)realloc(used, nc);
                memset(t + used_cap, 0, nc - used_cap);
                used = t;
                used_cap = nc;
            }
            cand = 2 * (uint64_t)idx + 1;
            if (!used[idx] && is_prime_u64(last + cand + 1)) break;
            idx++;
        }
        used[idx] = 1;
        if (seq_len == seq_cap) {
            seq_cap *= 2;
            seq = (uint64_t *)realloc(seq, seq_cap * sizeof(uint64_t));
        }
        seq[seq_len++] = cand;
        /* position p = seq_len (1-based); fixed if cand == 2p-1 */
        if (cand == 2 * (uint64_t)seq_len - 1) {
            if (fixed_len == fixed_cap) {
                fixed_cap *= 2;
                fixed = (uint64_t *)realloc(fixed, fixed_cap * sizeof(uint64_t));
            }
            fixed[fixed_len++] = cand;
        }
    }
    return (seq_t)fixed[(size_t)n - 1];
}
