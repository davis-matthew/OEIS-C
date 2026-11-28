/*
 * A291276  Primes p such that p does not divide any term of the Apery-like
 *          sequence A002893.
 * https://oeis.org/A291276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that p divides no term of A002893. By
 *            Lucas-type congruence, A002893(m) mod p is the product of
 *            A002893(digit) over the base-p digits of m, so p divides some
 *            term iff p | A002893(d) for some 0<=d<p. Computed with the
 *            recurrence (n+1)^2 a(n+1) = (10n^2+10n+3) a(n) - 9n^2 a...
 * Range:     u8 n <= 14, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A291276_isprime(uint64_t x) {
	if (x < 2) return false;
	for (uint64_t d = 2; d * d <= x; d++)
		if (x % d == 0) return false;
	return true;
}

static bool A291276_good(uint64_t p) {
	uint64_t *inv = (uint64_t *)malloc((p + 2) * sizeof(uint64_t));
	if (!inv) return false;
	inv[1] = 1;
	for (uint64_t i = 2; i < p; i++)
		inv[i] = (p - (p / i) * inv[p % i] % p) % p;
	uint64_t prev = 1 % p, cur = 3 % p;
	bool ok = true;
	if (cur == 0) ok = false;
	for (uint64_t n = 1; ok && n + 1 <= p - 1; n++) {
		uint64_t nm = n % p;
		uint64_t c1 = (10 * nm % p * nm % p + 10 * nm + 3) % p;
		uint64_t c2 = 9 * nm % p * nm % p;
		uint64_t t = (c1 * cur % p + p - c2 * prev % p) % p;
		uint64_t iv = inv[n + 1];
		uint64_t nx = t * iv % p * iv % p;
		if (nx == 0) ok = false;
		prev = cur;
		cur = nx;
	}
	free(inv);
	return ok;
}

seq_t a(idx_t n) {
	static uint64_t *list = 0;
	static size_t cnt = 0, cap = 0;
	static uint64_t cand = 1;
	while (cnt < (size_t)n) {
		cand++;
		if (A291276_isprime(cand) && A291276_good(cand)) {
			if (cnt == cap) {
				cap = cap ? cap * 2 : 64;
				list = (uint64_t *)realloc(list, cap * sizeof(uint64_t));
			}
			list[cnt++] = cand;
		}
	}
	return (seq_t)list[n - 1];
}
