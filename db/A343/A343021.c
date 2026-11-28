/*
 * A343021  Positions of records in A343016.
 * https://oeis.org/A343021
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = position of n-th record in A343016, where A343016(k) =
 *            least m>=0 with m*k+sopfr(k) not prime; found by a search over k
 *            (k<=5 tried one by one, then multiples of 6)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A343021_sopfr(uint64_t n)
{
	uint64_t sum = 0, t = n;
	while (t % 2 == 0 && t > 1) { sum += 2; t /= 2; }
	for (uint64_t p = 3; p * p <= t; p += 2) {
		while (t % p == 0) { sum += p; t /= p; }
	}
	if (t > 1) sum += t;
	return sum;
}

static uint64_t A343021_val(uint64_t k)
{
	uint64_t s = A343021_sopfr(k);
	uint64_t m = 0;
	for (;;) {
		uint64_t v = m * k + s;
		if (v < 2 || !is_prime_u64(v)) return m;
		m++;
	}
}

seq_t a(idx_t n)
{
	static uint64_t rec[64];
	static int cnt = 0;
	static uint64_t next_k = 1;
	static int64_t best = -1;
	static bool done = false;
	const uint64_t LIMIT = 4000000000ULL;

	while ((uint64_t)cnt < n && !done && cnt < 64) {
		uint64_t k = next_k;
		if (k > LIMIT) { done = true; break; }
		if (k < 6) next_k = k + 1;
		else if (k == 6) next_k = 12;
		else next_k = k + 6;
		int64_t v = (int64_t)A343021_val(k);
		if (v > best) {
			best = v;
			rec[cnt++] = k;
		}
	}
	if (n >= 1 && (uint64_t)n <= (uint64_t)cnt) return (seq_t)rec[n - 1];
	return (seq_t)0;
}
