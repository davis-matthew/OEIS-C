/*
 * A144676  Primes in A090831.
 * https://oeis.org/A144676
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard
 * Formula:   a(n) = A090831(A144675(n)); search over k for A090831(k) prime,
 *            where A090831(k) = prime(k)^1 + prime(k-1)^2 + ... + prime(1)^k,
 *            primality via trial division + Miller-Rabin
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: full, pass, 6 terms through n = 6 (2026-11-26)
 * Helpers:   ipow_idx, mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow_idx.h"
#include "../utils/mulmod_seq.h"

static int *A144676_pl = NULL;
static idx_t A144676_pc = 0;
static idx_t A144676_pcap = 0;

static void A144676_gen(idx_t n) {
    if (A144676_pc >= n) return;
    int cand = (A144676_pc == 0) ? 2 : A144676_pl[A144676_pc - 1] + 1;
    while (A144676_pc < n) {
        int ok = 1;
        for (idx_t i = 0; i < A144676_pc; ++i) {
            int p = A144676_pl[i];
            if ((int64_t)p * p > cand) break;
            if (cand % p == 0) { ok = 0; break; }
        }
        if (ok) {
            if (A144676_pc == A144676_pcap) {
                A144676_pcap = A144676_pcap ? A144676_pcap * 2 : 16;
                A144676_pl = (int *)realloc(A144676_pl, A144676_pcap * sizeof(int));
            }
            A144676_pl[A144676_pc++] = cand;
        }
        ++cand;
    }
}

static seq_t A090831_a(idx_t n) {
    A144676_gen(n);
    seq_t sum = 0;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t p = (seq_t)A144676_pl[i - 1];
        sum += ipow_idx(p, n - i + 1);
    }
    return sum;
}

/* SHARED_HELPER: modular exponentiation with seq_t exponent */
static seq_t A144676_powmod(seq_t b, seq_t e, seq_t m) {
    seq_t r = 1;
    r = r % m;
    b = b % m;
    while (e > 0) {
        if ((e & 1) != 0) r = mulmod_seq(r, b, m);
        e >>= 1;
        if (e > 0) b = mulmod_seq(b, b, m);
    }
    return r;
}

/* SHARED_HELPER: Miller-Rabin probable-prime test on seq_t */
static bool A144676_isprime(seq_t m) {
    static const int sp[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,
                             53,59,61,67,71,73,79,83,89,97};
    const int nsp = (int)(sizeof(sp) / sizeof(sp[0]));
    if (m < 2) return false;
    for (int i = 0; i < nsp; ++i) {
        if (m == sp[i]) return true;
        if (m % sp[i] == 0) return false;
    }
    if (m < 97 * 97) return true;
    seq_t d = m - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    seq_t mm1 = m - 1;
    for (int i = 0; i < 12; ++i) {
        seq_t b = (seq_t)sp[i];
        seq_t x = A144676_powmod(b, d, m);
        if (x == 1 || x == mm1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod_seq(x, x, m);
            if (x == mm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

#define A144676_MAXT 64
static idx_t A144676_idx[A144676_MAXT];
static idx_t A144676_found = 0;
static idx_t A144676_next = 1;

seq_t a(idx_t n) {
    if (n == 0 || n > A144676_MAXT) return 0;
    while (A144676_found < n) {
        seq_t v = A090831_a(A144676_next);
        if (A144676_isprime(v)) {
            A144676_idx[A144676_found++] = A144676_next;
        }
        ++A144676_next;
    }
    return A090831_a(A144676_idx[n - 1]);
}
