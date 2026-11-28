/*
 * A064627  Positive integers not in A064494.
 * https://oeis.org/A064627
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer v such that the Shotgun trajectory
 *            of v never stabilizes (v not in A064494); search
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* Follow value v forward through T[2], T[3], ...; true if it settles at a finite position. */
static bool A064627_settles(uint64_t v)
{
    uint64_t pos = v;
    for (uint64_t k = 2;; ++k) {
        if (k > pos) return true;
        if (pos % k == 0) {
            uint64_t t = pos / k;
            if (t == 1) return false;      /* pos == k -> 2k, doubles forever */
            if (t & 1u) pos += k; else pos -= k;
        }
    }
}

static uint64_t *A064627_list = 0;
static uint64_t A064627_cnt = 0, A064627_cap = 0, A064627_next = 1;

seq_t a(idx_t n)
{
    while (A064627_cnt < (uint64_t)n) {
        uint64_t v = A064627_next++;
        if (!A064627_settles(v)) {
            if (A064627_cnt == A064627_cap) {
                A064627_cap = A064627_cap ? A064627_cap * 2 : 1024;
                A064627_list = (uint64_t *)realloc(A064627_list, A064627_cap * sizeof(uint64_t));
            }
            A064627_list[A064627_cnt++] = v;
        }
    }
    return (seq_t)A064627_list[n - 1];
}
