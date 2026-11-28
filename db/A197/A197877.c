/*
 * A197877  Smallest number m such that A096535(m) = n.
 * https://oeis.org/A197877
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with A096535(m) = n, where
 *            A096535(0)=A096535(1)=1, A096535(m) =
 *            (A096535(m-1)+A096535(m-2)) mod m; found by scanning the
 *            recurrence and recording first occurrences
 * Range:     u8 n <= 3, u16 n <= 500, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 10000 terms through n = 9999 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A197877_first = NULL;
static uint64_t A197877_cap = 0;
static uint64_t A197877_cur = 0;
static uint64_t A197877_p1 = 0, A197877_p2 = 0;

static void A197877_reset(uint64_t cap)
{
    if (A197877_first) free(A197877_first);
    A197877_first = (uint64_t *)calloc((size_t)cap, sizeof(uint64_t));
    A197877_cap = cap;
    if (!A197877_first) { A197877_cap = 0; return; }
    A197877_first[1] = 1;          /* A096535(0) = 1, stored as m+1 */
    A197877_cur = 2;
    A197877_p2 = 1;
    A197877_p1 = 1;
}

seq_t a(idx_t n)
{
    uint64_t want = (uint64_t)n;
    if (A197877_cap == 0 || want >= A197877_cap) {
        uint64_t cap = want + 1;
        if (cap < 20000) cap = 20000;
        A197877_reset(cap);
        if (A197877_cap == 0) return (seq_t)0;
    }
    while (A197877_first[want] == 0) {
        uint64_t v = (A197877_p1 + A197877_p2) % A197877_cur;
        if (v < A197877_cap && A197877_first[v] == 0)
            A197877_first[v] = A197877_cur + 1;
        A197877_p2 = A197877_p1;
        A197877_p1 = v;
        A197877_cur++;
    }
    return (seq_t)(A197877_first[want] - 1);
}
