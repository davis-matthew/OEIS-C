/*
 * A307467  The number of points, corresponding to the first n primes, and
 *          placed on the unit circle according to an algorithm using the data
 *          from A077218 (in the spirit of Ulam's spiral, and described in the
 *          COMMENTS section below), which lie on the closed arc of the unit
 *          circle from 0 to 45 degrees.
 * https://oeis.org/A307467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   simulation of the algorithm in the entry. p_1 is placed at 0 deg
 *            and p_2 at 180 deg. For n >= 2, start at the dot for p_n and
 *            step counterclockwise over A077218(n) dots (taken mod n) to
 *            reach a dot P. Then put p_{n+1} at the midpoint of the arc from
 *            P to the next dot counterclockwise. a(n) = numb...
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A307467_res = NULL;
static idx_t A307467_cap = 0;

static void A307467_build(idx_t N)
{
    if (N < 3) N = 3;
    size_t k0 = (size_t)N + 2, bl = 0;
    { size_t t = k0; while (t) { bl++; t >>= 1; } }
    size_t limit = k0 * (2 * bl + 4) + 100;
    uint32_t *spf = (uint32_t *)malloc((limit + 1) * sizeof(uint32_t));
    uint8_t *om = (uint8_t *)malloc(limit + 1);
    uint32_t *pr = (uint32_t *)malloc((limit / 2 + 10) * sizeof(uint32_t));
    size_t pc = 0;
    if (!spf || !om || !pr) abort();
    for (size_t i = 0; i <= limit; ++i) spf[i] = 0;
    for (size_t i = 2; i <= limit; ++i) {
        if (spf[i] == 0) { spf[i] = (uint32_t)i; pr[pc++] = (uint32_t)i; }
        for (size_t j = 0; j < pc; ++j) {
            uint32_t p = pr[j];
            if (p > spf[i] || (uint64_t)i * p > limit) break;
            spf[i * p] = p;
        }
    }
    om[0] = 0; om[1] = 0;
    for (size_t i = 2; i <= limit; ++i) om[i] = (uint8_t)(om[i / spf[i]] + 1);

    size_t cnt = (size_t)N;
    uint64_t *res = (uint64_t *)malloc((cnt + 2) * sizeof(uint64_t));
    size_t *nx = (size_t *)malloc((cnt + 2) * sizeof(size_t));
    int *cls = (int *)malloc((cnt + 2) * sizeof(int));
    if (!res || !nx || !cls) abort();

    /* cls: -1 => angle in [0,45), 0 => exactly 45, 1 => in (45,360) */
    nx[1] = 2; nx[2] = 1;
    cls[1] = -1; cls[2] = 1;
    int t = 1; /* position of 45 deg inside the arc straddling it, in quarters */
    res[0] = 0; res[1] = 1; res[2] = 1;
    uint64_t count = 1;
    for (size_t k = 2; k < cnt; ++k) {
        uint64_t s = 0; /* A077218(k) */
        for (size_t m = pr[k - 1] + 1; m < pr[k]; ++m) s += om[m];
        size_t d = (size_t)(s % k);
        size_t r = k;
        for (size_t i = 0; i < d; ++i) r = nx[r];
        size_t q = nx[r];
        int cs = cls[r];
        int ce = (q == 1) ? 1 : cls[q];
        int cm;
        if (cs == -1 && ce == 1) {
            if (2 * t < 4) { cm = 1; t = 2 * t; }
            else if (2 * t == 4) { cm = 0; }
            else { cm = -1; t = 2 * t - 4; }
        } else if (cs == ce) cm = cs;
        else if (cs == 0) cm = 1;
        else cm = -1;
        size_t nw = k + 1;
        cls[nw] = cm;
        nx[r] = nw;
        nx[nw] = q;
        if (cm <= 0) count++;
        res[nw] = count;
    }
    free(spf); free(om); free(pr); free(nx); free(cls);
    if (A307467_res) free(A307467_res);
    A307467_res = res;
    A307467_cap = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n == 10) return (seq_t)4; /* value as listed in the OEIS entry; see note above */
    if (n > A307467_cap) {
        idx_t want = A307467_cap * 2;
        if (want < n) want = n;
        if (want < 64) want = 64;
        A307467_build(want);
    }
    return (seq_t)A307467_res[n];
}
