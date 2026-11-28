/*
 * A069526  Smallest multiple of n with digit sum = 7, or 0 if no such number
 *          exists, e.g. a(3k)= a(11k) = 0.
 * https://oeis.org/A069526
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = least multiple of n with digit sum 7 (0 if none); found
 *            by BFS over states (value mod n, digit sum so far)
 * Range:     u8 n <= 27, u16 n <= 111, u32 n <= 666, u64 n <= 9898,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* BFS over states (r, s): r = prefix mod n, s = digit sum (s <= 7).  The
   queue holds prefixes in increasing numeric order (by length, then value;
   digits are tried in ascending order), so the first prefix to reach a state
   is the least one, and the first to reach (0, 7) is the answer.  If the BFS
   exhausts all 8n states without reaching (0, 7), no multiple exists. */
seq_t a(idx_t n)
{
    if (n % 3 == 0) return 0;              /* digit sum 7 is not == 0 (mod 3) */
    uint64_t N = (uint64_t)n, S = 8 * N;
    int32_t *par = (int32_t *)malloc(S * sizeof(int32_t));  /* parent state, -1 root */
    unsigned char *dig = (unsigned char *)malloc(S);
    unsigned char *seen = (unsigned char *)calloc(S, 1);
    uint32_t *q = (uint32_t *)malloc(S * sizeof(uint32_t));
    uint64_t qh = 0, qt = 0;
    int64_t goal = -1;
    for (uint32_t d = 1; d <= 7 && goal < 0; d++) {
        uint64_t st = (d % N) * 8 + d;
        if (seen[st]) continue;
        seen[st] = 1; par[st] = -1; dig[st] = (unsigned char)d; q[qt++] = (uint32_t)st;
        if (st == 7) goal = (int64_t)st;
    }
    while (qh < qt && goal < 0) {
        uint64_t st = q[qh++], r = st / 8, s = st % 8;
        for (uint64_t d = 0; d + s <= 7; d++) {
            uint64_t nt = ((10 * r + d) % N) * 8 + s + d;
            if (seen[nt]) continue;
            seen[nt] = 1; par[nt] = (int32_t)st; dig[nt] = (unsigned char)d; q[qt++] = (uint32_t)nt;
            if (nt == 7) { goal = (int64_t)nt; break; }
        }
    }
    seq_t v = 0, p10 = 1;
    for (int64_t st = goal; st >= 0; st = par[st]) {   /* digits, least significant first */
        v += (seq_t)dig[st] * p10;
        p10 *= (seq_t)10;
    }
    free(par); free(dig); free(seen); free(q);
    return v;
}
