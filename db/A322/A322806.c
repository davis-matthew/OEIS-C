/*
 * A322806  Lexicographically earliest such sequence a that a(i) = a(j) =>
 *          A285330(i) = A285330(j) for all i, j.
 * https://oeis.org/A322806
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A285330: a(n) = 1 + number
 *            of distinct values among A285330(1..n) first seen before the
 *            first occurrence of A285330(n). Computed by a sieve plus hashing
 *            of values
 * Range:     u8 n <= 302, u16 n <= 50128, u32 n <= 50752, u64 n <= 50527,
 *            u128 n <= 50644, big n <= 50357
 * Validated: full, timeout, 50357 terms through n = 50357 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

static void A322806_rec(size_t pos, uint64_t prod, const uint64_t *pr, size_t cnt,
                        uint64_t N, uint64_t *best)
{
    if (pos == cnt) {
        if (prod < N && prod > *best) *best = prod;
        return;
    }
    uint64_t p = pr[pos];
    uint64_t cur = prod;
    for (;;) {
        if (cur > (N - 1) / p) break;
        cur *= p;
        A322806_rec(pos + 1, cur, pr, cnt, N, best);
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    uint32_t *spf = (uint32_t *)calloc(N + 2, sizeof(uint32_t));
    uint32_t *pidx = (uint32_t *)calloc(N + 2, sizeof(uint32_t));
    size_t cap = 1;
    while (cap < 2 * N + 4) cap <<= 1;
    uint64_t *hkey = (uint64_t *)calloc(cap, sizeof(uint64_t));
    uint64_t *hcls = (uint64_t *)calloc(cap, sizeof(uint64_t));
    uint64_t classes = 0, result = 0;
    uint32_t pc = 0;
    size_t i, j, k;

    for (i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            pidx[i] = ++pc;
            for (j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    for (k = 1; k <= N; k++) {
        bool big = false;
        uint64_t key = 0;
        if (k > 1) {
            uint64_t pr[64], ex[64];
            size_t cnt = 0;
            size_t m = k;
            bool sqf = true;
            while (m > 1) {
                uint32_t p = spf[m];
                uint64_t e = 0;
                while (m % p == 0) { m /= p; e++; }
                pr[cnt] = p; ex[cnt] = e; cnt++;
                if (e > 1) sqf = false;
            }
            if (sqf) {
                for (i = 0; i < cnt; i++) {
                    uint32_t pi = pidx[pr[i]];
                    if (pi > 64) { big = true; break; }
                    key |= (uint64_t)1 << (pi - 1);
                }
            } else {
                uint64_t best = 0;
                A322806_rec(0, 1, pr, cnt, (uint64_t)k, &best);
                if (best == 0) best = 1;
                key = best;
            }
        }
        uint64_t cls;
        if (big) {
            cls = ++classes;
        } else {
            size_t h = (size_t)((key * 11400714819323198485ULL) >> 20) & (cap - 1);
            for (;;) {
                if (hcls[h] == 0) {
                    hkey[h] = key;
                    hcls[h] = ++classes;
                    cls = hcls[h];
                    break;
                }
                if (hkey[h] == key) { cls = hcls[h]; break; }
                h = (h + 1) & (cap - 1);
            }
        }
        if (k == N) result = cls;
    }

    free(spf); free(pidx); free(hkey); free(hcls);
    return (seq_t)result;
}
