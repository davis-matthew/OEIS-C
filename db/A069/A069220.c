/*
 * A069220  Denominator of Sum_{1<=k<=n, gcd(k,n)=1} 1/k.
 * https://oeis.org/A069220
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   L = Prod p^e_p over primes p <= n, p not dividing n (p^e_p <= n < p^(e_p+1));
 *            the numerator N = Sum_{gcd(k,n)=1} L/k; a(n) = L/gcd(N, L), with v_p(N) read
 *            mod p^e_p from the k divisible by p
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 28, u64 n <= 48, u128 n <= 96,
 *            big any n
 * Validated: full, pass, 2310 terms through n = 2310 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t g64(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

/* inverse of a unit u modulo m (extended Euclid) */
static uint64_t inv_mod(uint64_t u, uint64_t m)
{
    int64_t t = 0, nt = 1, r = (int64_t)m, nr = (int64_t)(u % m);
    while (nr) { int64_t q = r / nr, tmp; tmp = t - q * nt; t = nt; nt = tmp; tmp = r - q * nr; r = nr; nr = tmp; }
    return (uint64_t)(t < 0 ? t + (int64_t)m : t);
}

/* With L = p^e L', p not dividing L', the term L/k is == 0 (mod p^e) unless
   p | k; for k = p^v k' it is p^(e-v) L' / k'.  L' is a unit mod p, so
   v_p(N) = v_p(S_p) (capped at e) with S_p = Sum_{p | k} p^(e-v) / k' (mod p^e).
   The value is a product, exact mod 2^w in fixed widths. */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t den = 1;
    for (uint64_t p = 2; p <= N; p++) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
        if (!pr || N % p == 0) continue;
        uint64_t pe = p, e = 1;
        while (pe <= N / p) { pe *= p; e++; }
        uint64_t S = 0;
        for (uint64_t k = p; k <= N; k += p) {
            if (g64(k, N) != 1) continue;
            uint64_t kk = k, pv = 1;
            while (kk % p == 0) { kk /= p; pv *= p; }
            uint64_t term = (unsigned __int128)(pe / pv) * inv_mod(kk % pe, pe) % pe;
            S = (S + term) % pe;
        }
        uint64_t v = 0;                        /* v_p(S), capped at e */
        if (S == 0) v = e;
        else while (S % p == 0 && v < e) { S /= p; v++; }
        for (uint64_t i = v; i < e; i++) den *= (seq_t)p;
    }
    return den;
}
