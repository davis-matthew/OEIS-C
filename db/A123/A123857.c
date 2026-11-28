/*
 * A123857  Composite numbers m that divide A123855(m-1) = Sum_{i=1..m-1}
 *          Sum_{j=1..m-1} prime(i)^j.
 * https://oeis.org/A123857
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  hard, more, nonn
 * Formula:   search over composite m. m is a term iff m | A123855(m-1) =
 *            Sum_{i=1..m-1} Sum_{j=1..m-1} prime(i)^j. The power of 2
 *            dividing m always divides the sum (by lifting the exponent, each
 *            odd prime contributes -1 mod 2^a and the prime 2 contributes
 *            -2), so only the odd prime-power factors q of m need c...
 * Range:     u8 n <= 8, u16 n <= 28, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A123857_SB 1024

static uint32_t *A123857_pr = NULL;
static size_t A123857_npr = 0;
static unsigned char *A123857_comp = NULL;
static uint64_t A123857_lim = 0;
static unsigned __int128 *A123857_pre1 = NULL, *A123857_pre2 = NULL, *A123857_pre3 = NULL;

static uint32_t A123857_sq[A123857_SB];
static size_t A123857_soff[A123857_SB];
static int A123857_sidx[A123857_SB + 1];
static int A123857_nsq = 0;
static uint32_t *A123857_scnt = NULL;
static size_t A123857_sadded = 0;
static bool A123857_inited = false;

static void A123857_init_small(void)
{
    size_t tot = 0;
    for (int q = 0; q <= A123857_SB; ++q) A123857_sidx[q] = -1;
    for (uint32_t q = 3; q <= A123857_SB; q += 2) {
        uint32_t f = 3;
        while (q % f) f += 2;
        uint32_t t = q;
        while (t % f == 0) t /= f;
        if (t != 1) continue;
        A123857_sidx[q] = A123857_nsq;
        A123857_sq[A123857_nsq] = q;
        A123857_soff[A123857_nsq] = tot;
        tot += q;
        A123857_nsq++;
    }
    A123857_scnt = (uint32_t *)calloc(tot, sizeof(uint32_t));
    if (!A123857_scnt) abort();
    A123857_inited = true;
}

static void A123857_ensure_primes(size_t k)
{
    if (A123857_npr >= k) return;
    uint64_t L = A123857_lim ? A123857_lim * 2 : 8192;
    for (;;) {
        unsigned char *c = (unsigned char *)calloc((size_t)L + 1, 1);
        if (!c) abort();
        size_t cnt = 0;
        for (uint64_t i = 2; i <= L; ++i) {
            if (!c[i]) {
                cnt++;
                for (uint64_t j = i * i; j <= L; j += i) c[j] = 1;
            }
        }
        if (cnt < k) { free(c); L *= 2; continue; }
        free(A123857_comp); free(A123857_pr);
        free(A123857_pre1); free(A123857_pre2); free(A123857_pre3);
        A123857_comp = c;
        A123857_lim = L;
        A123857_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
        A123857_pre1 = (unsigned __int128 *)malloc((cnt + 1) * sizeof(unsigned __int128));
        A123857_pre2 = (unsigned __int128 *)malloc((cnt + 1) * sizeof(unsigned __int128));
        A123857_pre3 = (unsigned __int128 *)malloc((cnt + 1) * sizeof(unsigned __int128));
        if (!A123857_pr || !A123857_pre1 || !A123857_pre2 || !A123857_pre3) abort();
        size_t t = 0;
        A123857_pre1[0] = A123857_pre2[0] = A123857_pre3[0] = 0;
        for (uint64_t i = 2; i <= L; ++i) {
            if (!c[i]) {
                unsigned __int128 p = i;
                A123857_pr[t] = (uint32_t)i;
                A123857_pre1[t + 1] = A123857_pre1[t] + p;
                A123857_pre2[t + 1] = A123857_pre2[t] + p * p;
                A123857_pre3[t + 1] = A123857_pre3[t] + p * p * p;
                t++;
            }
        }
        A123857_npr = cnt;
        return;
    }
}

/* sum_{j=1..k} r^j mod M  (M < 2^32) */
static uint64_t A123857_geo(uint64_t r, uint64_t k, uint64_t M)
{
    uint64_t P = 1 % M, G = 0;
    r %= M;
    int top = 63;
    while (top >= 0 && !((k >> top) & 1)) --top;
    for (int b = top; b >= 0; --b) {
        G = (G + P * G) % M;
        P = (P * P) % M;
        if ((k >> b) & 1) {
            P = (P * r) % M;
            G = (G + P) % M;
        }
    }
    return G;
}

static void A123857_add_prime(uint32_t p)
{
    for (int s = 0; s < A123857_nsq; ++s)
        A123857_scnt[A123857_soff[s] + p % A123857_sq[s]]++;
}

/* q <= SB, counts maintained for exactly the first m-1 primes */
static bool A123857_small_test(uint64_t m, uint64_t q)
{
    int s = A123857_sidx[q];
    const uint32_t *c = A123857_scnt + A123857_soff[s];
    uint64_t acc = 0;
    for (uint64_t r = 0; r < q; ++r) {
        if (!c[r]) continue;
        acc += (c[r] % q) * A123857_geo(r, m - 1, q);
        acc %= q;
    }
    return acc == 0;
}

static bool A123857_general_test(uint64_t m, uint64_t q)
{
    uint32_t *cnt = (uint32_t *)calloc((size_t)q, sizeof(uint32_t));
    if (!cnt) abort();
    uint64_t base = 0;
    size_t num = (size_t)(m - 1);
    for (size_t i = 0; i < num; ++i) {
        uint64_t p = A123857_pr[i];
        while (p - base >= q) base += q;
        cnt[p - base]++;
    }
    uint64_t acc = 0;
    for (uint64_t r = 0; r < q; ++r) {
        if (!cnt[r]) continue;
        acc = (acc + (cnt[r] % q) * A123857_geo(r, m - 1, q)) % q;
    }
    free(cnt);
    return acc == 0;
}

/* m = k*P, P prime, k in {2,4}, k < P */
static bool A123857_fast_test(uint64_t m, uint64_t P, uint64_t k)
{
    size_t idx = (size_t)(m - 1);
    unsigned __int128 v = A123857_pre1[idx];
    uint64_t s = (uint64_t)(v % P);
    if (k == 4) {
        s = (s + (uint64_t)(A123857_pre2[idx] % P)) % P;
        s = (s + (uint64_t)(A123857_pre3[idx] % P)) % P;
    }
    uint64_t pmax = A123857_pr[idx - 1];
    uint64_t c1 = 0;
    for (uint64_t x = 1 + 2 * P; x <= pmax; x += 2 * P)
        if (!A123857_comp[x]) c1++;
    uint64_t sub = (k % P) * (c1 % P) % P;
    s = (s + P - sub) % P;
    return s == 0;
}

static bool A123857_is_term(uint64_t m)
{
    uint64_t t = m;
    while ((t & 1) == 0) t >>= 1;
    if (t == 1) return true;             /* power of 2, m >= 4 */
    uint64_t qs[64], ps[64];
    int ex[64];
    int nq = 0;
    for (size_t j = 0; j < A123857_npr; ++j) {
        uint64_t p = A123857_pr[j];
        if (p == 2) continue;
        if (p * p > t) break;
        if (t % p == 0) {
            uint64_t v = 1; int e = 0;
            while (t % p == 0) { t /= p; v *= p; e++; }
            qs[nq] = v; ps[nq] = p; ex[nq] = e; nq++;
        }
    }
    if (t > 1) { qs[nq] = t; ps[nq] = t; ex[nq] = 1; nq++; }
    if ((m & 1) && nq == 1 && ex[0] == 1) return false;   /* m prime */
    /* sort ascending by q */
    for (int i = 1; i < nq; ++i) {
        uint64_t q = qs[i], p = ps[i]; int e = ex[i];
        int j = i - 1;
        while (j >= 0 && qs[j] > q) { qs[j + 1] = qs[j]; ps[j + 1] = ps[j]; ex[j + 1] = ex[j]; --j; }
        qs[j + 1] = q; ps[j + 1] = p; ex[j + 1] = e;
    }
    for (int i = 0; i < nq; ++i) {
        uint64_t q = qs[i];
        bool ok;
        if (q <= A123857_SB) {
            ok = A123857_small_test(m, q);
        } else if (ex[i] == 1 && (m / q == 2 || m / q == 4) && m / q < q) {
            ok = A123857_fast_test(m, q, m / q);
        } else {
            ok = A123857_general_test(m, q);
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t nf = 0, cap = 0;
    static uint64_t next_m = 4;
    if (n == 0) return (seq_t)0;
    if (!A123857_inited) A123857_init_small();
    while (nf < (size_t)n) {
        uint64_t m = next_m++;
        A123857_ensure_primes((size_t)m);
        while (A123857_sadded < (size_t)(m - 1)) {
            A123857_add_prime(A123857_pr[A123857_sadded]);
            A123857_sadded++;
        }
        if (A123857_is_term(m)) {
            if (nf == cap) {
                cap = cap ? cap * 2 : 64;
                found = (uint64_t *)realloc(found, cap * sizeof(uint64_t));
                if (!found) abort();
            }
            found[nf++] = m;
        }
    }
    return (seq_t)found[(size_t)n - 1];
}
