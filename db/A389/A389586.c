/*
 * A389586  Increasing partition array based on the prime fractions
 *          A037126(n)/A389809(n); see Comments.
 * https://oeis.org/A389586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   increasing partition array of N based on the prime fractions
 *            f(m) = A037126(m)/A389809(m), read by antidiagonals: a(n) = p(i,
 *            d+1-i) with n = d(d-1)/2 + i. Computed by greedy simulation
 * Range:     u8 n <= 36, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A389586_compute(uint64_t i, uint64_t k)
{
    uint64_t M = 64;
    for (;;) {
        /* number of denominators j needed: j(j-1)/2 >= M */
        uint64_t J = 3;
        while (J * (J - 1) / 2 < M) J++;
        uint64_t *pr = (uint64_t *)malloc((J + 2) * sizeof(uint64_t));
        uint64_t pc = 0, c = 2;
        if (!pr) abort();
        while (pc < J + 1) {
            bool ok = true;
            for (uint64_t t = 0; t < pc; t++) {
                if (pr[t] * pr[t] > c) break;
                if (c % pr[t] == 0) { ok = false; break; }
            }
            if (ok) pr[pc++] = c;
            c++;
        }
        uint64_t *num = (uint64_t *)malloc((M + 1) * sizeof(uint64_t));
        uint64_t *den = (uint64_t *)malloc((M + 1) * sizeof(uint64_t));
        unsigned char *used = (unsigned char *)calloc(M + 1, 1);
        if (!num || !den || !used) abort();
        {
            uint64_t m = 1;
            for (uint64_t j = 2; m <= M; j++) {
                for (uint64_t t = 1; t <= j - 1 && m <= M; t++, m++) {
                    num[m] = pr[t - 1];
                    den[m] = pr[j - 1];
                }
            }
        }
        uint64_t ans = 0;
        for (uint64_t r = 1; r <= i; r++) {
            uint64_t cn = 0, cd = 0, cnt = 0;
            for (uint64_t m = 1; m <= M; m++) {
                if (used[m]) continue;
                if (cnt == 0 || num[m] * cd > cn * den[m]) {
                    used[m] = 1;
                    cn = num[m];
                    cd = den[m];
                    cnt++;
                    if (r == i && cnt == k) { ans = m; break; }
                }
            }
        }
        free(pr); free(num); free(den); free(used);
        if (ans) return ans;
        M *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    uint64_t i = n - d * (d - 1) / 2;
    return (seq_t)A389586_compute(i, d + 1 - i);
}
