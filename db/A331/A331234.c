/*
 * A331234  Triangular numbers having exactly 9 divisors.
 * https://oeis.org/A331234
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001110(k)^2-form: a(n) = (A000129(k)*A001333(k))^2 for
 *            the n-th k (searched in increasing order) such that A000129(k)
 *            and A001333(k) are both prime (search with Miller-Rabin
 *            primality tests)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

static seq_t A331234_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1;
    b = b % m;
    while (e > 0) {
        if (e % 2 == 1) r = (r * b) % m;
        e = e / 2;
        if (e > 0) b = (b * b) % m;
    }
    return r;
}

/* SHARED_HELPER: Miller-Rabin primality test on seq_t (deterministic below 3.3e24) */
static bool A331234_is_prime(seq_t n) {
    static const unsigned small[13] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41};
    if (n < 2) return false;
    for (int i = 0; i < 13; i++) {
        if (n == small[i]) return true;
        if (n % small[i] == 0) return false;
    }
    seq_t d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d = d / 2; s++; }
    for (int i = 0; i < 13; i++) {
        seq_t x = A331234_powmod((seq_t)small[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static void A331234_pq(idx_t k, seq_t *pp, seq_t *qq) {
    seq_t px = 0, py = 1, qx = 1, qy = 1, t;
    for (idx_t i = 0; i < k; i++) {
        t = py; py = 2 * py + px; px = t;
        t = qy; qy = 2 * qy + qx; qx = t;
    }
    *pp = px;
    *qq = qx;
}

seq_t a(idx_t n) {
    static idx_t found[16];
    static int cnt = 0;
    static idx_t next_k = 2;
    while ((idx_t)cnt < n && cnt < 16 && next_k <= 120) {
        idx_t k = next_k++;
        if (!is_prime(k)) continue;
        seq_t p, q;
        A331234_pq(k, &p, &q);
        if (A331234_is_prime(p) && A331234_is_prime(q)) found[cnt++] = k;
    }
    if (n < 1 || (idx_t)cnt < n) return 0;
    seq_t p, q;
    A331234_pq(found[n - 1], &p, &q);
    seq_t r = p * q;
    return r * r;
}
