/*
 * A343184  Positions of records in A001178.
 * https://oeis.org/A343184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = position of the n-th record (strict) of A001178(x) =
 *            number of iterations of A001175 needed to reach a fixed point;
 *            found by scanning x upward with a sieve and Pisano periods
 *            (pi(p) divides p-1 or 2(p+1)), memoized across calls
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 15, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t PR_L = 0;
static uint32_t *PR_spf = 0;
static uint32_t *PR_pp = 0;
static unsigned char *PR_memo = 0;
static uint64_t PR_memosz = 0;
static uint64_t PR_x = 1;
static int PR_best = -1;
static uint64_t PR_rec[64];
static int PR_nrec = 0;

static uint64_t pr_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void pr_grow(void) {
    uint64_t oldL = PR_L;
    uint64_t newL = oldL ? oldL * 2 : (1u << 16);
    uint64_t i, j;
    uint64_t oldmemo = PR_memosz;
    free(PR_spf);
    PR_spf = (uint32_t *)calloc(newL + 2, sizeof(uint32_t));
    for (i = 2; i <= newL + 1; i++) {
        if (PR_spf[i] == 0) {
            for (j = i; j <= newL + 1; j += i)
                if (PR_spf[j] == 0) PR_spf[j] = (uint32_t)i;
        }
    }
    PR_pp = (uint32_t *)realloc(PR_pp, (newL + 2) * sizeof(uint32_t));
    for (i = oldL ? oldL + 2 : 0; i < newL + 2; i++) PR_pp[i] = 0;
    PR_memosz = 4 * newL + 16;
    PR_memo = (unsigned char *)realloc(PR_memo, PR_memosz);
    for (i = oldmemo; i < PR_memosz; i++) PR_memo[i] = 0;
    PR_L = newL;
}

static int pr_is_id(uint64_t k, uint64_t p) {
    uint64_t a = 0, b = 1;
    int bit = 63;
    while (bit >= 0 && !((k >> bit) & 1)) bit--;
    for (; bit >= 0; bit--) {
        uint64_t c = a * ((2 * b + p - a) % p) % p;
        uint64_t d = (a * a + b * b) % p;
        if ((k >> bit) & 1) { a = d; b = (c + d) % p; }
        else { a = c; b = d; }
    }
    return a == 0 && b == 1 % p;
}

static uint64_t pr_prime_period(uint64_t p) {
    uint64_t N, m, q;
    uint64_t fq[24]; int fe[24]; int nf = 0, i;
    if (p == 2) return 3;
    if (p == 5) return 20;
    if (p <= PR_L && PR_pp[p]) return PR_pp[p];
    if (p % 5 == 1 || p % 5 == 4) N = p - 1; else N = 2 * (p + 1);
    m = N;
    if ((m & 1) == 0) {
        int e = 0;
        while ((m & 1) == 0) { m >>= 1; e++; }
        fq[nf] = 2; fe[nf] = e; nf++;
    }
    while (m > 1) {
        int e = 0;
        q = PR_spf[m];
        while (m % q == 0) { m /= q; e++; }
        fq[nf] = q; fe[nf] = e; nf++;
    }
    for (i = 0; i < nf; i++) {
        int e;
        for (e = 0; e < fe[i]; e++) {
            if (pr_is_id(N / fq[i], p)) N /= fq[i]; else break;
        }
    }
    if (p <= PR_L) PR_pp[p] = (uint32_t)N;
    return N;
}

static uint64_t pr_term(uint64_t p, int e) {
    uint64_t r = pr_prime_period(p);
    int i;
    for (i = 1; i < e; i++) r *= p;
    return r;
}

static uint64_t pr_pis(uint64_t m) {
    uint64_t res = 1, p;
    if (m <= 1) return 1;
    p = 2;
    while (m > PR_L + 1) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            {
                uint64_t t = pr_term(p, e);
                res = res / pr_gcd(res, t) * t;
            }
        }
        p += (p == 2) ? 1 : 2;
    }
    while (m > 1) {
        int e = 0;
        uint64_t q = PR_spf[m];
        while (m % q == 0) { m /= q; e++; }
        {
            uint64_t t = pr_term(q, e);
            res = res / pr_gcd(res, t) * t;
        }
    }
    return res;
}

static int pr_depth(uint64_t m) {
    int d;
    uint64_t q;
    if (m == 1) return 0;
    if (m < PR_memosz && PR_memo[m]) return PR_memo[m] - 1;
    q = pr_pis(m);
    if (q == m) d = 0; else d = 1 + pr_depth(q);
    if (m < PR_memosz && d < 254) PR_memo[m] = (unsigned char)(d + 1);
    return d;
}

seq_t a(idx_t n) {
    if (n < 1 || n > 60) return (seq_t)0;
    if (PR_L == 0) pr_grow();
    while ((uint64_t)PR_nrec < (uint64_t)n) {
        int d;
        while (PR_x > PR_L) pr_grow();
        d = pr_depth(PR_x);
        if (d > PR_best) {
            PR_best = d;
            PR_rec[PR_nrec++] = PR_x;
        }
        PR_x++;
    }
    return (seq_t)PR_rec[n - 1];
}
