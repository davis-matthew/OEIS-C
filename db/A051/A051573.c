/*
 * A051573  INVERTi transform of A000081 = [1, 2, 4, 9, 20, 48, 115, 286, 719,
 *          1842, 4766, 12486,...].
 * https://oeis.org/A051573
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n+2) - Sum_{k=0..n-1} b(k+2)*a(n-1-k), where b =
 *            A000081 (INVERTi transform of [b(2), b(3), ...] = [1, 2, 4, 9,
 *            20, ...]); b(n+1) = (1/n) * Sum_{k=1..n} (Sum_{d|k} d*b(d)) *
 *            b(n-k+1), b(1) = 1
 * Range:     u8 n <= 9, u16 n <= 14, u32 n <= 25, u64 n <= 47, u128 n <= 88,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

#define A81_MAX 32768

static seq_t A81_T[A81_MAX + 2];
static seq_t A81_P[A81_MAX + 2];
static seq_t A81_M[A81_MAX + 2];
static idx_t A81_cap = 0;

static void a81_build(idx_t N)
{
    idx_t L = N;
    seq_t *P = A81_P;
    seq_t *M = A81_M;
    seq_t *T = A81_T;
    idx_t i, k, m, j;

    for (i = 0; i <= L; i++) { P[i] = 0; M[i] = 0; }
    for (i = 0; i <= N + 1; i++) T[i] = 0;
    P[0] = 1;
    T[0] = 0;
    T[1] = 1;

    for (k = 1; k < N; k++) {
        seq_t c = T[k];
        idx_t J = (L - 1) / k;
        M[0] = 1;
        for (j = 1; j <= J; j++) {
            unsigned long long r = (unsigned long long)(M[j - 1] % (seq_t)j);
            unsigned long long g = gcd_u64(r, (unsigned long long)j);
            seq_t x = M[j - 1] / (seq_t)g;
            seq_t y = (c + (seq_t)(j - 1)) / (seq_t)((unsigned long long)j / g);
            M[j] = x * y;
        }
        for (m = L - 1; m >= k; m--) {
            seq_t sum = P[m];
            idx_t r = m - k;
            for (j = 1;; j++) {
                sum += M[j] * P[r];
                if (r < k) break;
                r -= k;
            }
            P[m] = sum;
        }
        T[k + 1] = P[k];
    }
}

static seq_t A000081_a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A81_MAX) n = A81_MAX;
    if (n > A81_cap) {
        idx_t nc = A81_cap + A81_cap / 2;
        if (nc < n) nc = n;
        if (nc < 16) nc = 16;
        if (nc > A81_MAX) nc = A81_MAX;
        a81_build(nc);
        A81_cap = nc;
    }
    return A81_T[n];
}

/* ---- exact A000081 for small indices in 192-bit limbs ---- */
#define LMAX 100
static uint64_t LA[LMAX + 2][3];
static uint64_t LC[LMAX + 2][3];
static int L_ready = 0;

static void l3_mul(const uint64_t *x, const uint64_t *y, uint64_t *out)
{
    uint64_t r[3] = {0, 0, 0};
    int i, j;
    for (i = 0; i < 3; i++) {
        unsigned __int128 carry = 0;
        for (j = 0; i + j < 3; j++) {
            unsigned __int128 t = (unsigned __int128)x[i] * y[j] + r[i + j] + carry;
            r[i + j] = (uint64_t)t;
            carry = t >> 64;
        }
    }
    out[0] = r[0]; out[1] = r[1]; out[2] = r[2];
}

static void l3_add(uint64_t *acc, const uint64_t *x)
{
    unsigned __int128 carry = 0;
    int i;
    for (i = 0; i < 3; i++) {
        unsigned __int128 t = (unsigned __int128)acc[i] + x[i] + carry;
        acc[i] = (uint64_t)t;
        carry = t >> 64;
    }
}

static void l3_divsmall(uint64_t *x, uint64_t d)
{
    unsigned __int128 rem = 0;
    int i;
    for (i = 2; i >= 0; i--) {
        unsigned __int128 cur = (rem << 64) | x[i];
        x[i] = (uint64_t)(cur / d);
        rem = cur % d;
    }
}

static void l_build(void)
{
    int n, k, d;
    uint64_t t[3], s[3], dd[3];
    for (n = 0; n <= LMAX + 1; n++) {
        LA[n][0] = LA[n][1] = LA[n][2] = 0;
        LC[n][0] = LC[n][1] = LC[n][2] = 0;
    }
    LA[1][0] = 1;
    LC[1][0] = 1;
    for (n = 1; n < LMAX; n++) {
        s[0] = s[1] = s[2] = 0;
        for (k = 1; k <= n; k++) {
            l3_mul(LC[k], LA[n - k + 1], t);
            l3_add(s, t);
        }
        l3_divsmall(s, (uint64_t)n);
        LA[n + 1][0] = s[0]; LA[n + 1][1] = s[1]; LA[n + 1][2] = s[2];
        /* LC[n+1] = sum_{d | n+1} d * LA[d] */
        for (d = 1; d <= n + 1; d++) {
            if ((n + 1) % d) continue;
            dd[0] = (uint64_t)d; dd[1] = 0; dd[2] = 0;
            l3_mul(dd, LA[d], t);
            l3_add(LC[n + 1], t);
        }
    }
    L_ready = 1;
}

static seq_t l_to_seq(const uint64_t *x)
{
    seq_t v = 0;
    int i, q;
    for (i = 2; i >= 0; i--) {
        for (q = 0; q < 4; q++) v = v * (seq_t)65536;
        v = v + (seq_t)x[i];
    }
    return v;
}

static int seq_is_fixed_width(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x = x * (seq_t)2;
    return x == 0;
}

static seq_t b_term(idx_t m, int fixed)
{
    if (m <= LMAX) {
        if (!L_ready) l_build();
        return l_to_seq(LA[m]);
    }
    if (fixed) return 0; /* term far beyond fixed-width range anyway */
    return A000081_a(m);
}

seq_t a(idx_t n)
{
    idx_t i, k;
    int fixed = seq_is_fixed_width();
    seq_t *s = mem_new(seq_t, n + 1);
    seq_t *r = mem_new(seq_t, n + 1);
    seq_t result;
    for (i = 0; i <= n; i++) s[i] = b_term(i + 2, fixed);
    for (i = 0; i <= n; i++) {
        seq_t sum = 0;
        for (k = 0; k < i; k++) sum += s[k] * r[i - 1 - k];
        r[i] = s[i] - sum;
    }
    result = r[n];
    mem_free(s);
    mem_free(r);
    return result;
}
