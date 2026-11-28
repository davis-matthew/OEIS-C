/*
 * A037258  First differences of A037257.
 * https://oeis.org/A037258
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A037257(n+1) - A037257(n); A037257 is built by a greedy
 *            search over three disjoint sets
 * Range:     u8 n <= 16, u16 n <= 339, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 10000 terms through n = 9999 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static inline bool A037257_member(const seq_t *arr, size_t len, seq_t val)
{
    size_t lo = 0, hi = len;
    while (lo < hi) {
        size_t mid = lo + ((hi - lo) >> 1);
        seq_t v = arr[mid];
        if (v == val) return true;
        if (v < val)     lo = mid + 1;
        else             hi = mid;
    }
    return false;
}

static inline seq_t A037257_find_next_delta(seq_t start, seq_t prev_d,
                                    const seq_t *A, size_t lenA,
                                    const seq_t *D1, size_t lenD1,
                                    const seq_t *DD, size_t lenDD)
{
    for (seq_t cand = start; ; ++cand) {
        if (!A037257_member(A,  lenA,      cand) &&
            !A037257_member(D1, lenD1,    cand) &&
            !A037257_member(DD, lenDD,    cand)) {
            seq_t new_d = prev_d + cand;
            if (!A037257_member(A,  lenA,      new_d) &&
                !A037257_member(D1, lenD1,    new_d) &&
                !A037257_member(DD, lenDD,    new_d)) {
                return cand;
            }
        }
    }
}

static seq_t A037257_a(idx_t n)
{
    static seq_t *A   = NULL, *D1 = NULL, *DD = NULL;
    static size_t capA = 0, capD1 = 0, capDD = 0;
    static size_t lenA = 0, lenD1 = 0, lenDD = 0;
    static seq_t next_start = 1;
    static bool init = false;

    if (!init) {
        capA   = 8;  A   = mem_new(seq_t, capA);
        capD1  = 8;  D1  = mem_new(seq_t, capD1);
        capDD  = 8;  DD  = mem_new(seq_t, capDD);

        A[0] = 1;  A[1] = 3;  lenA = 2;
        D1[0] = 2;
        lenD1 = 1;
        lenDD = 0;
        init = true;
    }

    while (lenA <= (size_t)n) {
        seq_t prev_d = D1[lenD1 - 1];

        seq_t delta = A037257_find_next_delta(next_start, prev_d, A, lenA, D1, lenD1, DD, lenDD);

        seq_t new_d = prev_d + delta;
        seq_t new_a = A[lenA - 1] + new_d;

        if (lenD1 == capD1) {
            capD1 = capD1 ? capD1 * 2 : 8;
            D1 = mem_resize(seq_t, D1, capD1);
        }
        D1[lenD1++] = new_d;

        if (lenA == capA) {
            capA = capA ? capA * 2 : 8;
            A = mem_resize(seq_t, A, capA);
        }
        A[lenA++] = new_a;

        if (lenDD == capDD) {
            capDD = capDD ? capDD * 2 : 8;
            DD = mem_resize(seq_t, DD, capDD);
        }
        DD[lenDD++] = delta;

        next_start = delta + 1;
    }

    return A[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t hi = A037257_a(n + 1);
    seq_t lo = A037257_a(n);
    return hi - lo;
}
