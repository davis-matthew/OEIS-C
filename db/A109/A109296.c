/*
 * A109296  Location of first occurrence of n consecutive 0's in A108737.
 * https://oeis.org/A109296
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A108737(k..k+n-1) are all 0; found by
 *            generating A108737 and tracking zero runs
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint8_t *A109296_bits = NULL;
static size_t A109296_cap = 0, A109296_size = 0;
static uint64_t A109296_hist = 0;
static uint8_t *A109296_seen[64];
static int A109296_maxlen = 0;
static uint64_t A109296_first[66];
static int A109296_run = 0;
static uint64_t A109296_next_m = 0;

static void A109296_push(int bit)
{
    if (A109296_size == A109296_cap) {
        size_t nc = A109296_cap ? A109296_cap * 2 : 4096;
        A109296_bits = (uint8_t *)realloc(A109296_bits, nc);
        A109296_cap = nc;
    }
    A109296_bits[A109296_size++] = (uint8_t)bit;
    A109296_hist = (A109296_hist << 1) | (uint64_t)bit;
    for (int len = 1; len <= A109296_maxlen; ++len) {
        if (A109296_size >= (size_t)len) {
            uint64_t mask = (len >= 64) ? ~0ULL : ((1ULL << len) - 1);
            uint64_t w = A109296_hist & mask;
            A109296_seen[len][w >> 3] |= (uint8_t)(1u << (w & 7));
        }
    }
    if (bit == 0) {
        A109296_run++;
        if (A109296_run < 64 && A109296_first[A109296_run] == 0)
            A109296_first[A109296_run] = (uint64_t)A109296_size - (uint64_t)A109296_run + 1;
    } else {
        A109296_run = 0;
    }
}

static void A109296_alloc_len(int len)
{
    size_t bytes = ((size_t)1 << len) / 8 + 1;
    A109296_seen[len] = (uint8_t *)calloc(bytes, 1);
    uint64_t h = 0;
    uint64_t mask = (1ULL << len) - 1;
    for (size_t i = 0; i < A109296_size; ++i) {
        h = (h << 1) | A109296_bits[i];
        if (i + 1 >= (size_t)len) {
            uint64_t w = h & mask;
            A109296_seen[len][w >> 3] |= (uint8_t)(1u << (w & 7));
        }
    }
    A109296_maxlen = len;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > 40) return 0;
    while (A109296_first[n] == 0) {
        uint64_t m = A109296_next_m++;
        uint8_t u[64];
        int len;
        if (m == 0) { len = 1; u[0] = 0; }
        else {
            uint64_t t = m; len = 0;
            while (t) { t >>= 1; len++; }
            t = m;
            for (int i = len - 1; i >= 0; --i) { u[i] = (uint8_t)(t & 1); t >>= 1; }
        }
        while (A109296_maxlen < len) A109296_alloc_len(A109296_maxlen + 1);
        if (A109296_seen[len][m >> 3] & (1u << (m & 7))) continue;
        size_t kmax = A109296_size < (size_t)len ? A109296_size : (size_t)len;
        int k;
        for (k = (int)kmax; k > 0; --k) {
            int ok = 1;
            for (int j = 0; j < k; ++j)
                if (A109296_bits[A109296_size - k + j] != u[j]) { ok = 0; break; }
            if (ok) break;
        }
        for (int j = k; j < len; ++j) A109296_push(u[j]);
    }
    return (seq_t)A109296_first[n];
}
