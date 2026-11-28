/*
 * A277710  Square array A(r,c), where each row r lists all numbers k for
 *          which A264977(k) = r, read by downwards antidiagonals: A(1,1),
 *          A(1,2), A(2,1), A(1,3), A(2,2), A(3,1), etc.
 * https://oeis.org/A277710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(r,c) = c-th smallest k with A264977(k) = r (A264977(0)=0,
 *            A264977(1)=1, A264977(2k)=2*A264977(k), A264977(2k+1)=A264977(k)
 *            XOR A264977(k+1)); array read by antidiagonals, computed by
 *            scanning a growing table
 * Range:     u8 n <= 30, u16 n <= 1139, u32 n <= 1225, u64 n <= 1225,
 *            u128 n <= 1225, big any n
 * Validated: full, pass, 1225 terms through n = 1225 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A277710_tab = 0;
static uint64_t A277710_len = 0;

static int A277710_grow(uint64_t newlen)
{
    uint32_t *p = (uint32_t *)realloc(A277710_tab, (size_t)newlen * sizeof(uint32_t));
    uint64_t i;
    if (!p) return 0;
    A277710_tab = p;
    for (i = A277710_len; i < newlen; i++) {
        if (i == 0) p[i] = 0;
        else if (i == 1) p[i] = 1;
        else if ((i & 1) == 0) p[i] = p[i >> 1] << 1;
        else p[i] = p[i >> 1] ^ p[(i >> 1) + 1];
    }
    A277710_len = newlen;
    return 1;
}

seq_t a(idx_t n)
{
    const uint64_t LIMIT = 1ULL << 27;
    uint64_t d = 1, nn = (uint64_t)n, r, c, cnt = 0, k;
    uint32_t target;
    if (nn == 0) return 0;
    while (d * (d + 1) / 2 < nn) d++;
    {
        uint64_t pos = nn - d * (d - 1) / 2; /* 1..d */
        r = pos;
        c = d + 1 - pos;
    }
    target = (uint32_t)r;
    if (A277710_len == 0) {
        if (!A277710_grow(4096)) return 0;
    }
    k = 1;
    for (;;) {
        for (; k < A277710_len; k++) {
            if (A277710_tab[k] == target) {
                cnt++;
                if (cnt == c) return (seq_t)k;
            }
        }
        if (A277710_len >= LIMIT) return 0;
        if (!A277710_grow(A277710_len << 1)) return 0;
    }
}
