/*
 * A134673  A051731 + A127448 - I where I is the Identity matrix (A023531).
 * https://oeis.org/A134673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = k*mu(n/k) + 1 if k | n and k < n; T(n,k) = n if k = n;
 *            T(n,k) = 0 otherwise; read by rows (a(n) = A051731(n) +
 *            A127448(n) - A023531(n))
 * Range:     i8 n <= 93, i16 n <= 93, i32 n <= 93, i64 n <= 93, i128 n <= 93,
 *            big any n
 * Validated: partial, pass, 93 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* SHARED_HELPER: Moebius function of a uint64_t by trial division */
static int a134673_mobius(uint64_t n)
{
    int mu = 1;
    uint64_t p;
    if (n <= 1) return 1;
    for (p = 2; p <= n / p; ++p) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            mu = -mu;
        }
    }
    if (n > 1) mu = -mu;
    return mu;
}

seq_t a(idx_t n)
{
    /* smallest row r with r(r+1)/2 >= n */
    uint64_t lo = 1, hi = 6074000999ULL + 2000000000ULL; /* > sqrt(2*2^64) */
    uint64_t r, k;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 cum = (unsigned __int128)mid * (mid + 1) / 2;
        if (cum >= (unsigned __int128)n) hi = mid;
        else lo = mid + 1;
    }
    r = lo;
    k = (uint64_t)((unsigned __int128)n - (unsigned __int128)(r - 1) * r / 2);

    if (k == r) return (seq_t)r;
    if (r % k != 0) return (seq_t)0;
    {
        int mu = a134673_mobius(r / k);
        return (seq_t)k * (seq_t)mu + (seq_t)1;
    }
}
