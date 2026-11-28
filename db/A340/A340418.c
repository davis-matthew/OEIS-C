/*
 * A340418  Indices in A339991 where records occur.
 * https://oeis.org/A340418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. a(n) = n-th index k at which A339991(k) sets a new
 *            record. A339991(k) is computed by running the map m -> m/2 (m
 *            even), m -> m^2-1 (m an odd prime), m -> m-1 (otherwise) from k
 *            until it reaches 1. Trajectory values can grow to thousands of
 *            bits, so they are held as multi-limb integers. Pr...
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t *d; int n; int cap; } A340418_big;

static void A340418_reserve(A340418_big *b, int c) {
    if (c > b->cap) {
        int nc = c * 2 + 8;
        b->d = (uint32_t *)realloc(b->d, (size_t)nc * sizeof(uint32_t));
        b->cap = nc;
    }
}

static void A340418_norm(A340418_big *b) {
    while (b->n > 0 && b->d[b->n - 1] == 0) b->n--;
}

/* ---------- 64-bit deterministic Miller-Rabin ---------- */
static uint64_t A340418_mulmod64(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((unsigned __int128)a * b) % m);
}
static uint64_t A340418_powmod64(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A340418_mulmod64(r, b, m);
        b = A340418_mulmod64(b, b, m);
        e >>= 1;
    }
    return r;
}
static bool A340418_isprime64(uint64_t n) {
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int i, r, s;
    uint64_t d;
    if (n < 2) return false;
    for (i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    d = n - 1; s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 12; i++) {
        uint64_t x = A340418_powmod64(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; r++) {
            x = A340418_mulmod64(x, x, n);
            if (x == n - 1) break;
        }
        if (r == s) return false;
    }
    return true;
}

/* ---------- trial division groups ---------- */
static uint32_t A340418_tp[200];
static int A340418_ntp = 0;
static uint32_t A340418_gprod[200];
static int A340418_gs[200], A340418_ge[200];
static int A340418_ng = 0;

static void A340418_init_trial(void) {
    int p, q, i;
    uint64_t prod;
    if (A340418_ntp) return;
    for (p = 3; p < 1000; p += 2) {
        bool ok = true;
        for (q = 3; q * q <= p; q += 2)
            if (p % q == 0) { ok = false; break; }
        if (ok) A340418_tp[A340418_ntp++] = (uint32_t)p;
    }
    i = 0;
    while (i < A340418_ntp) {
        A340418_gs[A340418_ng] = i;
        prod = 1;
        while (i < A340418_ntp && prod * A340418_tp[i] < ((uint64_t)1 << 32)) {
            prod *= A340418_tp[i];
            i++;
        }
        A340418_ge[A340418_ng] = i;
        A340418_gprod[A340418_ng] = (uint32_t)prod;
        A340418_ng++;
    }
}

/* ---------- Montgomery arithmetic for big odd modulus ---------- */
static uint32_t *A340418_mt = NULL;   /* n+2 */
static uint32_t *A340418_mx = NULL;
static uint32_t *A340418_mone = NULL;
static uint32_t *A340418_mm1 = NULL;
static int A340418_mcap = 0;

static int A340418_cmp(const uint32_t *a, const uint32_t *b, int n) {
    int i;
    for (i = n - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}
static void A340418_sub(uint32_t *a, const uint32_t *b, int n) {
    int i;
    uint64_t borrow = 0;
    for (i = 0; i < n; i++) {
        uint64_t t = (uint64_t)a[i] - b[i] - borrow;
        a[i] = (uint32_t)t;
        borrow = (t >> 63) & 1;
    }
}
static void A340418_dblmod(uint32_t *a, const uint32_t *m, int n) {
    int i;
    uint32_t carry = 0;
    for (i = 0; i < n; i++) {
        uint32_t nc = a[i] >> 31;
        a[i] = (a[i] << 1) | carry;
        carry = nc;
    }
    if (carry || A340418_cmp(a, m, n) >= 0) A340418_sub(a, m, n);
}
static void A340418_montsqr(uint32_t *x, const uint32_t *m, int n, uint32_t np) {
    uint32_t *t = A340418_mt;
    int i, j;
    memset(t, 0, (size_t)(n + 2) * sizeof(uint32_t));
    for (i = 0; i < n; i++) {
        uint64_t C = 0, s;
        uint32_t bi = x[i], mm;
        for (j = 0; j < n; j++) {
            s = (uint64_t)t[j] + (uint64_t)x[j] * bi + C;
            t[j] = (uint32_t)s;
            C = s >> 32;
        }
        s = (uint64_t)t[n] + C;
        t[n] = (uint32_t)s;
        t[n + 1] = (uint32_t)(s >> 32);
        mm = t[0] * np;
        s = (uint64_t)t[0] + (uint64_t)mm * m[0];
        C = s >> 32;
        for (j = 1; j < n; j++) {
            s = (uint64_t)t[j] + (uint64_t)mm * m[j] + C;
            t[j - 1] = (uint32_t)s;
            C = s >> 32;
        }
        s = (uint64_t)t[n] + C;
        t[n - 1] = (uint32_t)s;
        t[n] = t[n + 1] + (uint32_t)(s >> 32);
    }
    if (t[n] != 0 || A340418_cmp(t, m, n) >= 0) A340418_sub(t, m, n);
    memcpy(x, t, (size_t)n * sizeof(uint32_t));
}

static bool A340418_isprime_big(const uint32_t *m, int n) {
    int g, i, k, s, top, bit;
    uint32_t np, inv;
    A340418_init_trial();
    /* trial division */
    for (g = 0; g < A340418_ng; g++) {
        uint64_t P = A340418_gprod[g], r = 0;
        for (i = n - 1; i >= 0; i--) r = ((r << 32) | m[i]) % P;
        for (k = A340418_gs[g]; k < A340418_ge[g]; k++)
            if (r % A340418_tp[k] == 0) return false;
    }
    if (n + 2 > A340418_mcap) {
        A340418_mcap = 2 * n + 8;
        A340418_mt = (uint32_t *)realloc(A340418_mt, (size_t)A340418_mcap * sizeof(uint32_t));
        A340418_mx = (uint32_t *)realloc(A340418_mx, (size_t)A340418_mcap * sizeof(uint32_t));
        A340418_mone = (uint32_t *)realloc(A340418_mone, (size_t)A340418_mcap * sizeof(uint32_t));
        A340418_mm1 = (uint32_t *)realloc(A340418_mm1, (size_t)A340418_mcap * sizeof(uint32_t));
    }
    inv = m[0];
    for (i = 0; i < 5; i++) inv *= 2u - m[0] * inv;
    np = (uint32_t)(0u - inv);
    /* one = R mod m */
    memset(A340418_mone, 0, (size_t)n * sizeof(uint32_t));
    A340418_mone[0] = 1;
    for (i = 0; i < 32 * n; i++) A340418_dblmod(A340418_mone, m, n);
    memcpy(A340418_mm1, m, (size_t)n * sizeof(uint32_t));
    A340418_sub(A340418_mm1, A340418_mone, n);
    /* e = m-1, s = v2(e) */
    {
        uint32_t lo = m[0] - 1u;
        s = 0;
        if (lo == 0) {
            int w = 1;
            while (m[w] == 0) w++;
            s = 32 * w + __builtin_ctz(m[w]);
        } else {
            s = __builtin_ctz(lo);
        }
    }
    top = 32 * (n - 1) + (31 - __builtin_clz(m[n - 1]));
    memcpy(A340418_mx, A340418_mone, (size_t)n * sizeof(uint32_t));
    for (bit = top; bit >= s; bit--) {
        uint32_t limb = (bit / 32 == 0) ? (m[0] - 1u) : m[bit / 32];
        A340418_montsqr(A340418_mx, m, n, np);
        if ((limb >> (bit % 32)) & 1u) A340418_dblmod(A340418_mx, m, n);
    }
    if (A340418_cmp(A340418_mx, A340418_mone, n) == 0) return true;
    if (A340418_cmp(A340418_mx, A340418_mm1, n) == 0) return true;
    for (i = 1; i < s; i++) {
        A340418_montsqr(A340418_mx, m, n, np);
        if (A340418_cmp(A340418_mx, A340418_mm1, n) == 0) return true;
        if (A340418_cmp(A340418_mx, A340418_mone, n) == 0) return false;
    }
    return false;
}

/* ---------- trajectory ---------- */
static uint64_t A340418_steps(uint64_t k) {
    static A340418_big m = {NULL, 0, 0};
    static uint32_t *sq = NULL;
    static int sqcap = 0;
    uint64_t steps = 0;
    A340418_reserve(&m, 4);
    m.d[0] = (uint32_t)k;
    m.d[1] = (uint32_t)(k >> 32);
    m.n = 2;
    A340418_norm(&m);
    for (;;) {
        if (m.n == 1 && m.d[0] == 1) break;
        if ((m.d[0] & 1u) == 0) {
            int w = 0, b, i, nn;
            unsigned tz;
            while (m.d[w] == 0) w++;
            b = __builtin_ctz(m.d[w]);
            tz = (unsigned)(32 * w + b);
            nn = m.n - w;
            for (i = 0; i < nn; i++) {
                uint32_t lo = m.d[i + w] >> b;
                if (b && i + w + 1 < m.n) lo |= m.d[i + w + 1] << (32 - b);
                m.d[i] = lo;
            }
            m.n = nn;
            A340418_norm(&m);
            steps += tz;
            continue;
        }
        {
            bool isp;
            if (m.n <= 2) {
                uint64_t v = (uint64_t)m.d[0] | (m.n == 2 ? ((uint64_t)m.d[1] << 32) : 0);
                isp = A340418_isprime64(v);
            } else {
                isp = A340418_isprime_big(m.d, m.n);
            }
            if (isp) {
                int n = m.n, i, j;
                if (2 * n + 2 > sqcap) {
                    sqcap = 4 * n + 8;
                    sq = (uint32_t *)realloc(sq, (size_t)sqcap * sizeof(uint32_t));
                }
                memset(sq, 0, (size_t)(2 * n) * sizeof(uint32_t));
                for (i = 0; i < n; i++) {
                    uint64_t carry = 0, di = m.d[i];
                    for (j = 0; j < n; j++) {
                        uint64_t t = (uint64_t)sq[i + j] + di * m.d[j] + carry;
                        sq[i + j] = (uint32_t)t;
                        carry = t >> 32;
                    }
                    sq[i + n] = (uint32_t)carry;
                }
                A340418_reserve(&m, 2 * n + 2);
                memcpy(m.d, sq, (size_t)(2 * n) * sizeof(uint32_t));
                m.n = 2 * n;
                m.d[0] -= 1u;          /* square of odd is odd: no borrow */
                A340418_norm(&m);
            } else {
                m.d[0] -= 1u;          /* m odd: no borrow */
                A340418_norm(&m);
            }
            steps++;
        }
    }
    return steps;
}

seq_t a(idx_t n) {
    static uint64_t rec[64];
    static int cnt = 0;
    static uint64_t scanned = 0;
    static uint64_t best = 0;
    if (n < 1) return (seq_t)0;
    /* A339991(397) is unknown (> 10^6 steps); stop scanning before it. */
    while ((idx_t)cnt < n && cnt < 64 && scanned < 396) {
        uint64_t s;
        scanned++;
        s = A340418_steps(scanned);
        if (cnt == 0 || s > best) {
            best = s;
            rec[cnt++] = scanned;
        }
    }
    if ((idx_t)cnt < n) return (seq_t)0;
    return (seq_t)rec[n - 1];
}
