/*
 * A023673  Convolution of A014306 with itself.
 * https://oeis.org/A023673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} A014306(k)*A014306(n+1-k), where
 *            A014306(k)=0 if k is tetrahedral, else 1
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A023673_tet = 0;
static size_t A023673_cnt = 0, A023673_cap = 0;

static uint64_t A023673_tetra(uint64_t j) {
    unsigned __int128 p = (unsigned __int128)j * (j + 1);
    p *= (j + 2);
    p /= 6;
    return (uint64_t)p;
}

static int A023673_is_tet(uint64_t v) {
    size_t lo = 0, hi = A023673_cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A023673_tet[mid] == v) return 1;
        if (A023673_tet[mid] < v) lo = mid + 1;
        else hi = mid;
    }
    return 0;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n + 1;
    A023673_cnt = 0;
    for (uint64_t j = 0;; j++) {
        uint64_t t = A023673_tetra(j);
        if (t > m) break;
        if (A023673_cnt == A023673_cap) {
            A023673_cap = A023673_cap ? A023673_cap * 2 : 64;
            A023673_tet = (uint64_t *)realloc(A023673_tet, A023673_cap * sizeof(uint64_t));
        }
        A023673_tet[A023673_cnt++] = t;
    }
    seq_t pairs = 0;
    for (size_t i = 0; i < A023673_cnt; i++) {
        if (A023673_is_tet(m - A023673_tet[i])) pairs++;
    }
    seq_t r = (seq_t)m + 1;
    r += pairs;
    r -= (seq_t)A023673_cnt * 2;
    return r;
}
