/*
 * A065037  Inverse permutation to A036552.
 * https://oeis.org/A065037
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of n in A036552 (list of pairs (m,2m), m the
 *            least unused positive number); computed by simulating A036552
 *            and recording positions
 * Range:     u8 n <= 192, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A065037_pos = NULL;   /* position of each value, 0 = unused */
static size_t A065037_cap = 0;
static uint64_t A065037_next = 1;      /* least candidate for m */
static uint64_t A065037_pairs = 0;     /* pairs generated so far */

static void A065037_ensure(size_t need)
{
    if (need < A065037_cap) return;
    size_t nc = A065037_cap ? A065037_cap : 16;
    while (nc <= need) nc <<= 1;
    A065037_pos = (uint64_t *)realloc(A065037_pos, nc * sizeof(uint64_t));
    memset(A065037_pos + A065037_cap, 0, (nc - A065037_cap) * sizeof(uint64_t));
    A065037_cap = nc;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A065037_ensure((size_t)(2 * n + 2));
    while (A065037_pos[(size_t)n] == 0) {
        while (A065037_next < A065037_cap && A065037_pos[(size_t)A065037_next] != 0)
            ++A065037_next;
        A065037_ensure((size_t)(2 * A065037_next + 2));
        uint64_t m = A065037_next;
        A065037_pos[(size_t)m] = 2 * A065037_pairs + 1;
        A065037_pos[(size_t)(2 * m)] = 2 * A065037_pairs + 2;
        ++A065037_pairs;
        ++A065037_next;
    }
    return (seq_t)A065037_pos[(size_t)n];
}
