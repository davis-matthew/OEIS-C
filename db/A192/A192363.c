/*
 * A192363  a(n) = (A053664(n+1)-A053664(n)) / A002110(n).
 * https://oeis.org/A192363
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A053664(n+1)-A053664(n))/A002110(n) = t_{n+1}, where
 *            A053664(k) = A053664(k-1) + t_k*A002110(k-1) is the CRT step (0
 *            <= t_k < prime(k)), computed modulo prime(k)
 * Range:     u8 n <= 64, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *c363_p = NULL;
static uint64_t *c363_t = NULL;
static size_t c363_cnt = 0;
static size_t c363_cap = 0;

static uint64_t c363_pw(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static void c363_extend(size_t need)
{
    if (c363_cap < need) {
        size_t nc = c363_cap ? c363_cap : 64;
        while (nc < need) nc *= 2;
        c363_p = (uint64_t *)realloc(c363_p, nc * sizeof(uint64_t));
        c363_t = (uint64_t *)realloc(c363_t, nc * sizeof(uint64_t));
        if (!c363_p || !c363_t) abort();
        c363_cap = nc;
    }
    while (c363_cnt < need) {
        size_t k = c363_cnt + 1;
        uint64_t p;
        if (c363_cnt == 0) {
            p = 2;
        } else {
            uint64_t c = c363_p[c363_cnt - 1] + 1;
            for (;; c++) {
                int isp = 1;
                size_t i;
                for (i = 0; i < c363_cnt; i++) {
                    uint64_t q = c363_p[i];
                    if (q * q > c) break;
                    if (c % q == 0) { isp = 0; break; }
                }
                if (isp) break;
            }
            p = c;
        }
        {
            uint64_t xm = 0, Mm = 1 % p, diff, inv, t;
            size_t j;
            for (j = 0; j < c363_cnt; j++) {
                xm = (xm + c363_t[j] % p * Mm) % p;
                Mm = Mm * (c363_p[j] % p) % p;
            }
            diff = ((uint64_t)k % p + p - xm) % p;
            inv = c363_pw(Mm, p - 2, p);
            t = diff * inv % p;
            c363_p[c363_cnt] = p;
            c363_t[c363_cnt] = t;
            c363_cnt++;
        }
    }
}

seq_t a(idx_t n)
{
    c363_extend((size_t)n + 1);
    return (seq_t)c363_t[n];
}
