/*
 * A246258  Transpose of array A246259.
 * https://oeis.org/A246258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A246259 read by the transposed antidiagonals (swap row
 *            and column); the array is found by search: k is placed in row j,
 *            the least j >= 1 with A003961^j(k) == 1 (mod 4)
 * Range:     u8 n <= 23, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/next_prime.h"

static int A246258_row(uint64_t k) {
    uint64_t cur[64];
    int cnt = 0;
    uint64_t m = k;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            if (e & 1) cur[cnt++] = p;
        }
    }
    if (m > 1) cur[cnt++] = m;
    int j = 0;
    for (;;) {
        j++;
        int parity = 0;
        for (int i = 0; i < cnt; i++) {
            cur[i] = next_prime(cur[i]);
            if ((cur[i] & 3) == 3) parity ^= 1;
        }
        if (parity == 0) return j;
        if (j > 100000) return j;
    }
}

#define A246258_MAXROW 64
static uint64_t *A246258_data[A246258_MAXROW + 1];
static size_t A246258_cnt[A246258_MAXROW + 1];
static size_t A246258_cap[A246258_MAXROW + 1];
static uint64_t A246258_scanned = 0;

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t i = N - (d - 1) * d / 2;
    /* transpose: row and column swapped relative to A246259 */
    uint64_t r = d + 1 - i;
    uint64_t c = i;
    if (r > A246258_MAXROW) return (seq_t)0;
    while (A246258_cnt[r] < c) {
        uint64_t k = ++A246258_scanned;
        int rw = A246258_row(k);
        if (rw <= A246258_MAXROW) {
            if (A246258_cnt[rw] == A246258_cap[rw]) {
                size_t nc = A246258_cap[rw] ? A246258_cap[rw] * 2 : 16;
                A246258_data[rw] = (uint64_t *)realloc(A246258_data[rw], nc * sizeof(uint64_t));
                A246258_cap[rw] = nc;
            }
            A246258_data[rw][A246258_cnt[rw]++] = k;
        }
    }
    return (seq_t)A246258_data[r][c - 1];
}
