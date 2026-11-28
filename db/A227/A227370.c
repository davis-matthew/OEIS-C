/*
 * A227370  Permutation which maps between A227368 and A227369.
 * https://oeis.org/A227370
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A227183(A227369(n)); A227369(n) is the n-th k with
 *            A227183(k) a new value (incremental scan), A227183(k) = sum of
 *            partial sums of the binary run lengths of k, with 1 subtracted
 *            from every run after the first
 * Range:     u8 n <= 132, u16 n <= 132, u32 n <= 132, u64 n <= 132,
 *            u128 n <= 132, big any n
 * Validated: full, pass, 133 terms through n = 132 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A227370_val(uint64_t n)
{
    if (n == 0) return 0;
    uint64_t sum = 0, cum = 0;
    int run = 0;
    while (n > 0) {
        uint64_t bit = n & 1ULL;
        uint64_t len = 0;
        while (n > 0 && (n & 1ULL) == bit) { len++; n >>= 1; }
        uint64_t t = (run > 0) ? len - 1 : len;
        cum += t;
        sum += cum;
        run++;
    }
    return sum;
}

static unsigned char A227370_seen[16384];
static uint64_t *A227370_terms = 0;
static size_t A227370_cnt = 0, A227370_cap = 0;
static uint64_t A227370_next = 0;

static uint64_t A227370_pos(idx_t n)
{
    while (A227370_cnt <= (size_t)n) {
        uint64_t k = A227370_next++;
        uint64_t v = A227370_val(k);
        if (v < 16384 && !A227370_seen[v]) {
            A227370_seen[v] = 1;
            if (A227370_cnt == A227370_cap) {
                size_t nc = A227370_cap ? A227370_cap * 2 : 256;
                A227370_terms = (uint64_t *)realloc(A227370_terms, nc * sizeof(uint64_t));
                A227370_cap = nc;
            }
            A227370_terms[A227370_cnt++] = k;
        }
    }
    return A227370_terms[(size_t)n];
}

seq_t a(idx_t n)
{
    uint64_t k = A227370_pos(n);
    return (seq_t)A227370_val(k);
}
