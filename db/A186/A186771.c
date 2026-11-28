/*
 * A186771  Numbers m such that A186711(m) = 1.
 * https://oeis.org/A186771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(m) is the 3-smooth rank of the smaller number in each
 *            adjacent coprime pair (2^i, 3^j); such pairs are the record
 *            one-sided approximations of log2(3)
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

typedef struct { long double key; unsigned long long m; } A186771_ev;

static int A186771_cmp(const void *x, const void *y) {
    const A186771_ev *a = (const A186771_ev *)x, *b = (const A186771_ev *)y;
    if (a->m < b->m) return -1;
    if (a->m > b->m) return 1;
    return 0;
}

/* rank of 2^i among 3-smooth numbers */
static unsigned long long A186771_rank2(long long i, long double L) {
    unsigned long long c = 0;
    long long q;
    for (q = 0; ; q++) {
        long double t = (long double)i - (long double)q * L + 1e-13L;
        if (t < 0) break;
        c += (unsigned long long)t + 1;
    }
    return c;
}

/* rank of 3^j among 3-smooth numbers */
static unsigned long long A186771_rank3(long long j, long double L) {
    unsigned long long c = 0;
    long long q;
    for (q = 0; q <= j; q++) {
        long double t = (long double)(j - q) * L + 1e-13L;
        c += (unsigned long long)t + 1;
    }
    return c;
}

seq_t a(idx_t n) {
    const long double LN2 = 0.693147180559945309417232L;
    const long double LN3 = 1.098612288668109691395245L;
    const long double L = LN3 / LN2;   /* log2(3) */
    const long double AL = LN2 / LN3;  /* log3(2) */
    long double B = 64;
    for (;;) {
        long long imax = (long long)(B / LN2) + 2;
        long long jmax = (long long)(B / LN3) + 2;
        size_t cap = 16, cnt = 0, k;
        long long i, j;
        A186771_ev *ev = (A186771_ev *)malloc(cap * sizeof(A186771_ev));
        long double mn;
        size_t good = 0;
        unsigned long long res = 0;
        ev[cnt].key = 0; ev[cnt].m = 1; cnt++;
        mn = AL;
        for (i = 1; i <= imax; i++) {
            long double x = (long double)i * AL;
            long double c = (long double)(long long)x;
            if (c < x) c += 1;
            if (c - x < mn) {
                mn = c - x;
                if (cnt == cap) { cap *= 2; ev = (A186771_ev *)realloc(ev, cap * sizeof(A186771_ev)); }
                ev[cnt].key = (long double)i * LN2;
                ev[cnt].m = A186771_rank2(i, L);
                cnt++;
            }
        }
        mn = 1.0L;
        for (j = 1; j <= jmax; j++) {
            long double x = (long double)j * L;
            long double c = (long double)(long long)x;
            if (c < x) c += 1;
            if (c - x < mn) {
                mn = c - x;
                if (cnt == cap) { cap *= 2; ev = (A186771_ev *)realloc(ev, cap * sizeof(A186771_ev)); }
                ev[cnt].key = (long double)j * LN3;
                ev[cnt].m = A186771_rank3(j, L);
                cnt++;
            }
        }
        qsort(ev, cnt, sizeof(A186771_ev), A186771_cmp);
        for (k = 0; k < cnt; k++) if (ev[k].key <= B) good++;
        if (good >= (size_t)n) {
            res = ev[n - 1].m;
            free(ev);
            return (seq_t)res;
        }
        free(ev);
        B *= 2;
    }
}
