/*
 * A072947  Primes in A053065.
 * https://oeis.org/A072947
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among the terms of A053065 (A053065(1)=2; for
 *            k>1, A053065(k) = concat(A053065(k-1), p_k) if k odd,
 *            concat(p_k, A053065(k-1)) if k even); found by scanning k and a
 *            Miller-Rabin primality test
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 1, u64 n <= 2, u128 n <= 2,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mulmod_seq.h"

static bool A072947_mr_witness(seq_t n, seq_t a, seq_t d, int s)
{
    seq_t x = 1;
    seq_t b = a % n;
    seq_t e = d;
    while (e > 0) {
        if ((e & 1) != 0) x = mulmod_seq(x, b, n);
        b = mulmod_seq(b, b, n);
        e = e >> 1;
    }
    if (x == 1 || x == n - 1) return true;
    for (int i = 1; i < s; i++) {
        x = mulmod_seq(x, x, n);
        if (x == n - 1) return true;
    }
    return false;
}

static bool A072947_is_prime(seq_t n)
{
    static const int sp[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == (seq_t)sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    seq_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d = d >> 1; s++; }
    for (int i = 0; i < 12; i++) {
        if (!A072947_mr_witness(n, (seq_t)sp[i], d, s)) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    const int LIMIT = 60;
    int primes[64];
    int cnt = 0;
    for (int c = 2; cnt < LIMIT; c++) {
        bool ok = true;
        for (int i = 0; i < cnt; i++) {
            if (primes[i] * primes[i] > c) break;
            if (c % primes[i] == 0) { ok = false; break; }
        }
        if (ok) primes[cnt++] = c;
    }

    seq_t cur = 2;
    seq_t pw = 10;  /* 10^(digits of cur) */
    idx_t found = 0;
    if (A072947_is_prime(cur)) {
        found++;
        if (found == n) return cur;
    }
    for (int k = 2; k <= LIMIT; k++) {
        int p = primes[k - 1];
        seq_t pp = (seq_t)p;
        seq_t ppw = (p >= 100) ? 1000 : (p >= 10 ? 100 : 10);
        if (k & 1) {
            cur = cur * ppw + pp;
        } else {
            cur = pp * pw + cur;
        }
        pw = pw * ppw;
        if (A072947_is_prime(cur)) {
            found++;
            if (found == n) return cur;
        }
    }
    return 0;
}
