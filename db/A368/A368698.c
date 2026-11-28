/*
 * A368698  a(n) is the smallest positive k such that A005940(1+n) divides the
 *          oblong number k*(k+1).
 * https://oeis.org/A368698
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A344005(A005940(1+n)); smallest k>0 with N | k*(k+1), N =
 *            prod p^e from the Doudna factorization, by CRT over unitary
 *            splits N=A*B (k=0 mod A, k=-1 mod B), taking the minimum
 * Range:     u8 n <= 55, u16 n <= 483, u32 n <= 15855, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* inverse of a modulo b (gcd=1), result in [0,b); returns 0 if b==1 */
static seq_t a368698_inv(seq_t a, seq_t b)
{
    seq_t r0 = b, r1 = a % b;
    seq_t t0 = 0, t1 = 1;
    while (r1 != 0) {
        seq_t q = r0 / r1;
        seq_t s = (q * t1) % b;
        seq_t t2 = (t0 >= s) ? (t0 - s) : (t0 + (b - s));
        seq_t r2 = r0 - q * r1;
        r0 = r1; r1 = r2;
        t0 = t1; t1 = t2;
    }
    return t0;
}

seq_t a(idx_t n)
{
    static uint64_t primes[70];
    static int have = 0;
    if (!have) {
        int cnt = 0;
        uint64_t c = 2;
        while (cnt < 70) {
            bool ok = true;
            for (uint64_t d = 2; d * d <= c; d++)
                if (c % d == 0) { ok = false; break; }
            if (ok) primes[cnt++] = c;
            c++;
        }
        have = 1;
    }

    int ex[70];
    for (int i = 0; i < 70; i++) ex[i] = 0;
    idx_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) {
            ex[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }

    seq_t pw[70];
    int k = 0;
    seq_t N = 1;
    for (int i = 0; i < 70; i++) {
        if (ex[i] > 0) {
            seq_t v = 1;
            for (int j = 0; j < ex[i]; j++) v *= (seq_t)primes[i];
            pw[k++] = v;
            N *= v;
        }
    }

    seq_t best = N;
    bool have_best = false;
    unsigned long long subsets = 1ULL << k;
    for (unsigned long long mask = 0; mask < subsets; mask++) {
        seq_t A = 1;
        for (int i = 0; i < k; i++)
            if (mask & (1ULL << i)) A *= pw[i];
        seq_t B = N / A;
        seq_t inv = a368698_inv(A, B);
        seq_t t = (B - inv) % B;
        seq_t val = A * t;
        if (val == 0) val = N;
        if (!have_best || val < best) { best = val; have_best = true; }
    }
    return best;
}
