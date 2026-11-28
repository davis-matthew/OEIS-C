/*
 * A118164  Number of representations of A005243(n) as sum of consecutive
 *          earlier terms in A005243.
 * https://oeis.org/A118164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of ways to write A005243(n) as a sum of >= 2
 *            consecutive earlier terms of A005243; computed by a sieve that
 *            counts run sums
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned *A118164_res = NULL;
static idx_t A118164_cnt = 0;

static void A118164_build(idx_t n) {
    if (n < 2) n = 2;
    long long L = 2 * (long long)n + 100;
    for (;;) {
        unsigned *cnt = (unsigned *)calloc((size_t)(L + 1), sizeof(unsigned));
        long long *t = (long long *)malloc(sizeof(long long) * (size_t)(n + 2));
        unsigned *r = (unsigned *)calloc((size_t)(n + 2), sizeof(unsigned));
        idx_t c = 0;
        t[c++] = 1;
        t[c++] = 2;
        r[0] = 0;
        r[1] = 0;
        {
            long long s = t[1];
            for (idx_t j = 1; j-- > 0;) {
                s += t[j];
                if (s > L) break;
                cnt[s]++;
            }
        }
        long long v = t[c - 1] + 1;
        while (c < n && v <= L) {
            if (cnt[v]) {
                t[c] = v;
                r[c] = cnt[v];
                long long s = v;
                for (idx_t j = c; j-- > 0;) {
                    s += t[j];
                    if (s > L) break;
                    cnt[s]++;
                }
                c++;
            }
            v++;
        }
        free(cnt);
        free(t);
        if (c >= n) {
            free(A118164_res);
            A118164_res = r;
            A118164_cnt = c;
            return;
        }
        free(r);
        L *= 2;
    }
}

seq_t a(idx_t n) {
    if (n > A118164_cnt) {
        idx_t want = n < 64 ? 64 : n;
        if (want < 2 * A118164_cnt) want = 2 * A118164_cnt;
        A118164_build(want);
    }
    return (seq_t)A118164_res[n - 1];
}
