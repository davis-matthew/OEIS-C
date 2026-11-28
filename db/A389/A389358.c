/*
 * A389358  a(n) is the least k such that k + n * A001414(k) is prime.
 * https://oeis.org/A389358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{k : k + n*A001414(k) is prime}, found by searching k
 *            = 1, 2, 3,
 * Range:     u8 n <= 2729, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A001414_sopfr(uint64_t n)
{
	if (n == 1) return 0;
	uint64_t result = 0;
	uint64_t temp = n;
	while (temp % 2 == 0) {
		temp /= 2;
		result += 2;
	}
	for (uint64_t p = 3; temp / p >= p; p += 2) {
		while (temp % p == 0) {
			temp /= p;
			result += p;
		}
	}
	if (temp > 1) result += temp;
	return result;
}

static uint64_t A389358_mulmod(uint64_t x, uint64_t y, uint64_t m)
{
	return (uint64_t)(((unsigned __int128)x * y) % m);
}

static uint64_t A389358_powmod(uint64_t b, uint64_t e, uint64_t m)
{
	uint64_t r = 1 % m;
	b %= m;
	while (e) {
		if (e & 1) r = A389358_mulmod(r, b, m);
		b = A389358_mulmod(b, b, m);
		e >>= 1;
	}
	return r;
}

static bool A389358_isprime(uint64_t n)
{
	static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
	if (n < 2) return false;
	for (int i = 0; i < 12; i++) {
		if (n % bases[i] == 0) return n == bases[i];
	}
	uint64_t d = n - 1;
	int s = 0;
	while ((d & 1) == 0) {
		d >>= 1;
		s++;
	}
	for (int i = 0; i < 12; i++) {
		uint64_t x = A389358_powmod(bases[i], d, n);
		if (x == 1 || x == n - 1) continue;
		bool comp = true;
		for (int r = 1; r < s; r++) {
			x = A389358_mulmod(x, x, n);
			if (x == n - 1) {
				comp = false;
				break;
			}
		}
		if (comp) return false;
	}
	return true;
}

seq_t a(idx_t n)
{
	for (uint64_t k = 1;; k++) {
		uint64_t v = k + (uint64_t)n * A001414_sopfr(k);
		if (A389358_isprime(v)) return (seq_t)k;
	}
}
