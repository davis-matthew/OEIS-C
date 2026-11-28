/*
 * A242037  a(n) is the smallest k such that in the interval [1,k] of sequence
 *          A242034 all odd primes <= prime(n) are present.
 * https://oeis.org/A242037
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that every odd prime <= prime(n) occurs
 *            among A242034(1..k), where A242034(j) = lpf(m_j-3), m_j = j-th
 *            even m>=6 with lpf(m-1) > lpf(m-3); computed by a direct search
 *            that records the first index of each prime
 * Range:     u8 n <= 10, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A242037_LIM 4096

static uint64_t A242037_lpf(uint64_t n)
{
    if (n % 2 == 0) return 2;
    for (uint64_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return i;
    return n;
}

static bool A242037_isp(uint64_t n)
{
    if (n < 2) return false;
    for (uint64_t i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t first[A242037_LIM];
    static uint64_t next_m = 6;
    static uint64_t count = 0;

    /* p = prime(n) */
    uint64_t p = 1;
    for (idx_t c = 0; c < n; ) {
        p++;
        if (A242037_isp(p)) c++;
    }
    if (p >= A242037_LIM) return (seq_t)0;

    for (;;) {
        bool all = true;
        uint64_t mx = 0;
        for (uint64_t q = 3; q <= p; q += 2) {
            if (!A242037_isp(q)) continue;
            if (first[q] == 0) { all = false; break; }
            if (first[q] > mx) mx = first[q];
        }
        if (all) return (seq_t)mx;
        /* generate next term */
        for (;;) {
            uint64_t m = next_m;
            next_m += 2;
            uint64_t p3 = A242037_lpf(m - 3);
            if (A242037_lpf(m - 1) > p3) {
                count++;
                if (p3 < A242037_LIM && first[p3] == 0) first[p3] = count;
                break;
            }
        }
    }
}
