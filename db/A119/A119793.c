/*
 * A119793  Where record values of A119791 occur.
 * https://oeis.org/A119793
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   records of A119791 (A119791(1)=1, A119791(n)=d(n*A119791(n-1)));
 *            a(n) = index of n-th strict record, found by scanning
 * Range:     u8 n <= 16, u16 n <= 31, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static void A119793_addfac(uint64_t x, uint64_t *ps, int *es, int *cnt) {
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            int i;
            for (i = 0; i < *cnt; i++) if (ps[i] == p) break;
            if (i == *cnt) { ps[i] = p; es[i] = 0; (*cnt)++; }
            es[i] += e;
        }
    }
    if (x > 1) {
        int i;
        for (i = 0; i < *cnt; i++) if (ps[i] == x) break;
        if (i == *cnt) { ps[i] = x; es[i] = 0; (*cnt)++; }
        es[i] += 1;
    }
}

static uint64_t A119793_dcount(uint64_t n, uint64_t v) {
    uint64_t ps[64];
    int es[64];
    int cnt = 0;
    A119793_addfac(n, ps, es, &cnt);
    A119793_addfac(v, ps, es, &cnt);
    uint64_t d = 1;
    for (int i = 0; i < cnt; i++) d *= (uint64_t)(es[i] + 1);
    return d;
}

seq_t a(idx_t n) {
    static uint64_t recs[512];
    static size_t nrec = 0;
    static uint64_t k = 0;
    static uint64_t cur = 0;
    static uint64_t best = 0;
    if (n == 0) return 0;
    while (nrec < (size_t)n && nrec < 512) {
        k++;
        if (k == 1) cur = 1;
        else cur = A119793_dcount(k, cur);
        if (cur > best) {
            best = cur;
            recs[nrec++] = k;
        }
    }
    return (seq_t)recs[n - 1];
}
