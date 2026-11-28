/*
 * A177084  Ceiling(n/3)-perfect numbers.
 * https://oeis.org/A177084
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th m with Sum_{d|m, d<m} A002264(2+d) = A002264(2+m),
 *            found by a segmented sigma sieve. Since A002264(2+d) = (d +
 *            r(d))/3 with r(d) = (3 - d mod 3) mod 3, the condition is
 *            sigma(m) + 2*#{d|m: d==1 (mod 3)} + #{d|m: d==2 (mod 3)} = 2m +
 *            2r(m), so sigma(m) lies in [2m - 2*tau(m), 2m + 2]....
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 26, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A177084_S (1u << 16)
#define A177084_B 2700u   /* >= 2*max tau(m) for m < 2^32 */

static uint64_t A177084_found[512];
static size_t A177084_cnt = 0;
static uint64_t A177084_next = 1;
static uint32_t A177084_pr[7000];
static size_t A177084_np = 0;
static uint32_t A177084_pp[A177084_S];
static uint64_t A177084_sg[A177084_S];

static void A177084_init_primes(void)
{
    static unsigned char comp[65537];
    uint32_t i, j;
    if (A177084_np) return;
    for (i = 2; i <= 65536; i++) {
        if (!comp[i]) {
            A177084_pr[A177084_np++] = i;
            for (j = i * 2; j <= 65536; j += i) comp[j] = 1;
        }
    }
}

static void A177084_combine(uint64_t d[3], unsigned r, unsigned e)
{
    uint64_t nw[3] = {0, 0, 0};
    unsigned cur = 1, j, x;
    for (j = 0; j <= e; j++) {
        for (x = 0; x < 3; x++) nw[(x * cur) % 3] += d[x];
        cur = (cur * r) % 3;
    }
    d[0] = nw[0]; d[1] = nw[1]; d[2] = nw[2];
}

static int A177084_exact(uint64_t n)
{
    uint64_t m = n, sigma = 1, d[3] = {0, 1, 0};
    size_t i;
    for (i = 0; i < A177084_np; i++) {
        uint64_t p = A177084_pr[i];
        if (p * p > m) break;
        if (m % p == 0) {
            uint64_t pe = 1, sp = 1;
            unsigned e = 0;
            while (m % p == 0) { m /= p; pe *= p; sp += pe; e++; }
            sigma *= sp;
            A177084_combine(d, (unsigned)(p % 3), e);
        }
    }
    if (m > 1) {
        sigma *= (1 + m);
        A177084_combine(d, (unsigned)(m % 3), 1);
    }
    return sigma + 2 * d[1] + d[2] == 2 * n + 2 * ((3 - n % 3) % 3);
}

static void A177084_segment(uint64_t L)
{
    uint64_t H = L + A177084_S;
    uint32_t i;
    size_t pi;
    for (i = 0; i < A177084_S; i++) { A177084_pp[i] = 1; A177084_sg[i] = 1; }
    for (pi = 0; pi < A177084_np; pi++) {
        uint64_t p = A177084_pr[pi];
        uint64_t k, sp1 = 1 + p;
        uint32_t c, idx, p32 = (uint32_t)p;
        if (p * p >= H) break;
        k = (L + p - 1) / p;
        c = (uint32_t)(k % p);
        idx = (uint32_t)(k * p - L);
        for (; idx < A177084_S; idx += p32) {
            if (c) {
                A177084_sg[idx] *= sp1;
                A177084_pp[idx] *= p32;
            } else {
                uint64_t t = (L + idx) / p, pe = p;
                while (t % p == 0) { t /= p; pe *= p; }
                A177084_sg[idx] *= (pe * p - 1) / (p - 1);
                A177084_pp[idx] *= (uint32_t)pe;
            }
            if (++c == p32) c = 0;
        }
    }
    for (i = 0; i < A177084_S; i++) {
        uint64_t n = L + i;
        uint64_t P = A177084_pp[i], s = A177084_sg[i], sigma;
        if (n < 2) continue;
        if (P == n) {
            sigma = s;
        } else {
            uint64_t q;
            if (s >= 2 * P) continue;
            if (n > P * (2 * P + A177084_B)) continue;
            q = n / P;
            sigma = s * (1 + q);
        }
        if (sigma > 2 * n + 2 || sigma + A177084_B < 2 * n) continue;
        if (A177084_exact(n) && A177084_cnt < 512)
            A177084_found[A177084_cnt++] = n;
    }
}

seq_t a(idx_t n)
{
    A177084_init_primes();
    while (A177084_cnt < (size_t)n && A177084_cnt < 512) {
        if (A177084_next > 4294967295ULL - A177084_S) return (seq_t)0;
        A177084_segment(A177084_next);
        A177084_next += A177084_S;
    }
    if ((size_t)n > A177084_cnt) return (seq_t)0;
    return (seq_t)A177084_found[n - 1];
}
