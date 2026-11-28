/*
 * A387707  a(n) = A337345(A023196(n)), where A337345 is the number of
 *          divisors d of n for which A003961(d) > 2*d, and A023196 lists the
 *          nondeficient numbers, numbers k such that sigma(k) >= 2*k.
 * https://oeis.org/A387707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A337345(A023196(n)); A023196(n) is found by scanning k
 *            and testing sigma(k) >= 2k, A337345(m) counts divisors d of m
 *            with A003961(d) > 2*d
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A387707_isp(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t p = 2; p * p <= x; p++)
        if (x % p == 0) return false;
    return true;
}

static uint64_t A387707_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!A387707_isp(q)) q++;
    return q;
}

static bool A387707_nondef(uint64_t k)
{
    uint64_t m = k, s = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t t = 1, pp = 1;
            while (m % p == 0) {
                m /= p;
                pp *= p;
                t += pp;
            }
            s *= t;
        }
    }
    if (m > 1) s *= (m + 1);
    return s >= 2 * k;
}

static void A387707_enum(const uint64_t *pr, const uint64_t *qr, const int *ex,
                         size_t len, size_t pos, uint64_t d, uint64_t f,
                         uint64_t *cnt)
{
    if (pos == len) {
        if (f > 2 * d) ++(*cnt);
        return;
    }
    uint64_t dd = d, ff = f;
    for (int e = 0; e <= ex[pos]; e++) {
        A387707_enum(pr, qr, ex, len, pos + 1, dd, ff, cnt);
        dd *= pr[pos];
        ff *= qr[pos];
    }
}

static uint64_t A387707_count(uint64_t m)
{
    uint64_t pr[24], qr[24];
    int ex[24];
    size_t len = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            pr[len] = p; qr[len] = A387707_nextp(p); ex[len] = e; len++;
        }
    }
    if (m > 1) {
        pr[len] = m; qr[len] = A387707_nextp(m); ex[len] = 1; len++;
    }
    uint64_t cnt = 0;
    A387707_enum(pr, qr, ex, len, 0, 1, 1, &cnt);
    return cnt;
}

static uint64_t *A387707_tbl = NULL;
static uint64_t A387707_n = 0, A387707_cap = 0, A387707_k = 0;

seq_t a(idx_t n)
{
    while (A387707_n < (uint64_t)n) {
        A387707_k++;
        if (A387707_nondef(A387707_k)) {
            if (A387707_n == A387707_cap) {
                A387707_cap = A387707_cap ? A387707_cap * 2 : 1024;
                A387707_tbl = (uint64_t *)realloc(A387707_tbl, A387707_cap * sizeof(uint64_t));
            }
            A387707_tbl[A387707_n++] = A387707_k;
        }
    }
    return (seq_t)A387707_count(A387707_tbl[n - 1]);
}
