/*
 * A357978  Replace prime(k) with prime(A000009(k)) in the prime factorization
 *          of n.
 * https://oeis.org/A357978
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = Product_{p^e || n} prime(A000009(pi(p)))^e, i.e.
 *            multiplicative with a(prime(k)^e) = prime(A000009(k))^e.
 *            Computes pi(p) and prime(m) with a small sieve, using
 *            Lucy_Hedgehog prime counting plus a segmented sieve for large
 *            arguments
 * Range:     u8 n <= 70, u16 n <= 262, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define SMALL_LIM 2000000u
#define Q_MAX 791

static uint32_t *sm_primes = NULL;
static size_t sm_cnt = 0;

static void init_small(void)
{
    unsigned char *comp;
    uint32_t i, j;
    if (sm_primes) return;
    comp = (unsigned char *)calloc(SMALL_LIM + 1, 1);
    sm_primes = (uint32_t *)malloc(sizeof(uint32_t) * 150000);
    for (i = 2; i <= SMALL_LIM; i++) {
        if (!comp[i]) {
            sm_primes[sm_cnt++] = i;
            if ((uint64_t)i * i <= SMALL_LIM)
                for (j = i * i; j <= SMALL_LIM; j += i) comp[j] = 1;
        }
    }
    free(comp);
}

static uint64_t my_isqrt_u64(uint64_t x)
{
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

/* SHARED_HELPER: prime counting pi(x) by Lucy_Hedgehog method, O(x^(3/4)) */
static uint64_t lucy_pi(uint64_t x)
{
    uint64_t r, i, p, res;
    uint64_t *lo, *hi;
    if (x < 2) return 0;
    r = my_isqrt_u64(x);
    lo = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(r + 2));
    hi = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(r + 2));
    for (i = 1; i <= r; i++) { lo[i] = i - 1; hi[i] = x / i - 1; }
    lo[0] = 0;
    for (p = 2; p <= r; p++) {
        uint64_t sp, p2, lim;
        if (lo[p] == lo[p - 1]) continue;
        sp = lo[p - 1];
        p2 = p * p;
        lim = x / p2;
        if (lim > r) lim = r;
        for (i = 1; i <= lim; i++) {
            uint64_t d = i * p;
            if (d <= r) hi[i] -= hi[d] - sp;
            else hi[i] -= lo[x / d] - sp;
        }
        for (i = r; i >= p2; i--) lo[i] -= lo[i / p] - sp;
    }
    res = hi[1];
    free(lo);
    free(hi);
    return res;
}

static uint64_t prime_index(uint64_t p)
{
    size_t lo_i = 0, hi_i;
    init_small();
    if (p >= SMALL_LIM) return lucy_pi(p);
    hi_i = sm_cnt;
    while (lo_i < hi_i) {
        size_t mid = (lo_i + hi_i) / 2;
        if (sm_primes[mid] <= p) lo_i = mid + 1;
        else hi_i = mid;
    }
    return (uint64_t)lo_i;
}

static double my_ln(double x)
{
    int k = 0, i;
    double y, y2, s = 0.0, t;
    while (x >= 2.0) { x /= 2.0; k++; }
    y = (x - 1.0) / (x + 1.0);
    y2 = y * y;
    t = y;
    for (i = 1; i < 80; i += 2) { s += t / i; t *= y2; }
    return 2.0 * s + k * 0.6931471805599453;
}

static void seg_sieve(uint64_t L, uint64_t R, unsigned char *isp)
{
    size_t k;
    uint64_t len = R - L + 1, j;
    memset(isp, 1, (size_t)len);
    for (k = 0; k < sm_cnt; k++) {
        uint64_t q = sm_primes[k], start;
        if (q * q > R) break;
        start = ((L + q - 1) / q) * q;
        if (start < q * q) start = q * q;
        for (j = start; j <= R; j += q) isp[j - L] = 0;
    }
}

#define SEG_SZ ((uint64_t)1 << 18)

static uint64_t nth_prime_local(uint64_t m)
{
    double lm, llm, est;
    uint64_t x, c;
    unsigned char *buf;
    init_small();
    if (m <= sm_cnt) return sm_primes[m - 1];
    lm = my_ln((double)m);
    llm = my_ln(lm);
    est = (double)m * (lm + llm - 1.0 + (llm - 2.0) / lm);
    x = (uint64_t)est;
    if (x < SMALL_LIM) x = SMALL_LIM;
    c = lucy_pi(x);
    buf = (unsigned char *)malloc((size_t)SEG_SZ);
    if (c >= m) {
        uint64_t need = c - m + 1, hi = x;
        for (;;) {
            uint64_t lo = hi >= SEG_SZ + 1 ? hi - SEG_SZ + 1 : 2, j;
            seg_sieve(lo, hi, buf);
            for (j = hi + 1; j-- > lo;) {
                if (buf[j - lo] && --need == 0) { free(buf); return j; }
            }
            hi = lo - 1;
        }
    } else {
        uint64_t need = m - c, lo = x + 1;
        for (;;) {
            uint64_t hi = lo + SEG_SZ - 1, j;
            seg_sieve(lo, hi, buf);
            for (j = lo; j <= hi; j++) {
                if (buf[j - lo] && --need == 0) { free(buf); return j; }
            }
            lo = hi + 1;
        }
    }
}

static uint64_t qd[Q_MAX + 1];
static int qd_ready = 0;
static uint64_t pmemo[Q_MAX + 1];

static void init_qd(void)
{
    int j, s;
    if (qd_ready) return;
    memset(qd, 0, sizeof(qd));
    qd[0] = 1;
    for (j = 1; j <= Q_MAX; j++)
        for (s = Q_MAX; s >= j; s--) qd[s] += qd[s - j];
    qd_ready = 1;
}

static seq_t map_prime(uint64_t p, idx_t e)
{
    uint64_t k = prime_index(p), P;
    seq_t r = 1, q;
    idx_t i;
    init_qd();
    if (k > Q_MAX) return 0;
    if (!pmemo[k]) pmemo[k] = nth_prime_local(qd[k]);
    P = pmemo[k];
    q = (seq_t)P;
    for (i = 0; i < e; i++) r *= q;
    return r;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    idx_t m = n, d;
    for (d = 2; d <= m / d; d++) {
        if (m % d == 0) {
            idx_t e = 0;
            while (m % d == 0) { m /= d; e++; }
            res *= map_prime((uint64_t)d, e);
        }
    }
    if (m > 1) res *= map_prime((uint64_t)m, 1);
    return res;
}
