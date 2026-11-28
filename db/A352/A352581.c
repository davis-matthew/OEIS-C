/*
 * A352581  Numbers k such that A001414(k+1) = A001414(k)+1 and
 *          A001414(k)^2+3*A001414(k)+1 is prime.
 * https://oeis.org/A352581
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: k with sopfr(k+1) = sopfr(k)+1 and
 *            sopfr(k)^2+3*sopfr(k)+1 prime; sopfr by segmented sieve
 * Range:     u8 n <= 5, u16 n <= 17, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A352581_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
	return (uint64_t)((unsigned __int128)a * b % m);
}

static uint64_t A352581_powmod(uint64_t b, uint64_t e, uint64_t m)
{
	uint64_t r = 1;
	b %= m;
	while (e) {
		if (e & 1) r = A352581_mulmod(r, b, m);
		b = A352581_mulmod(b, b, m);
		e >>= 1;
	}
	return r;
}

static int A352581_isprime(uint64_t n)
{
	static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
	int i, j, r;
	uint64_t d;
	if (n < 2) return 0;
	for (i = 0; i < 12; i++) {
		if (n % bases[i] == 0) return n == bases[i];
	}
	d = n - 1;
	r = 0;
	while ((d & 1) == 0) { d >>= 1; r++; }
	for (i = 0; i < 12; i++) {
		uint64_t x = A352581_powmod(bases[i], d, n);
		int comp;
		if (x == 1 || x == n - 1) continue;
		comp = 1;
		for (j = 1; j < r; j++) {
			x = A352581_mulmod(x, x, n);
			if (x == n - 1) { comp = 0; break; }
		}
		if (comp) return 0;
	}
	return 1;
}

#define A352581_SEG ((uint64_t)1 << 18)

static uint64_t *A352581_terms = 0;
static uint64_t A352581_count = 0;
static uint64_t A352581_cap = 0;
static uint64_t A352581_next = 2;

static uint32_t *A352581_primes = 0;
static uint64_t A352581_np = 0;
static uint64_t A352581_plim = 0;

static uint64_t *A352581_sum = 0;
static uint64_t *A352581_prod = 0;

static void A352581_build_primes(uint64_t lim)
{
	unsigned char *c = (unsigned char *)calloc((size_t)lim + 1, 1);
	uint64_t i, j;
	free(A352581_primes);
	A352581_primes = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)lim / 2 + 16));
	A352581_np = 0;
	for (i = 2; i <= lim; i++) {
		if (c[i]) continue;
		A352581_primes[A352581_np++] = (uint32_t)i;
		for (j = i * i; j <= lim; j += i) c[j] = 1;
	}
	free(c);
	A352581_plim = lim;
}

static void A352581_segment(void)
{
	uint64_t lo = A352581_next;
	uint64_t hi = lo + A352581_SEG; /* inclusive */
	uint64_t i, pi;
	if (!A352581_sum) {
		A352581_sum = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)A352581_SEG + 1));
		A352581_prod = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)A352581_SEG + 1));
	}
	while (A352581_plim * A352581_plim < hi) {
		uint64_t s = 2 * A352581_plim + 1000;
		while (s * s < hi) s *= 2;
		A352581_build_primes(s);
	}
	for (i = 0; i <= A352581_SEG; i++) {
		A352581_sum[i] = 0;
		A352581_prod[i] = 1;
	}
	for (pi = 0; pi < A352581_np; pi++) {
		uint64_t p = A352581_primes[pi];
		uint64_t q;
		if (p * p > hi) break;
		for (q = p; q <= hi; q *= p) {
			uint64_t m = ((lo + q - 1) / q) * q;
			for (; m <= hi; m += q) {
				A352581_sum[m - lo] += p;
				A352581_prod[m - lo] *= p;
			}
			if (q > hi / p) break;
		}
	}
	for (i = 0; i <= A352581_SEG; i++) {
		uint64_t k = lo + i;
		if (A352581_prod[i] != k) A352581_sum[i] += k / A352581_prod[i];
	}
	for (i = 0; i < A352581_SEG; i++) {
		uint64_t s = A352581_sum[i];
		if (A352581_sum[i + 1] == s + 1 && A352581_isprime(s * s + 3 * s + 1)) {
			if (A352581_count == A352581_cap) {
				A352581_cap = A352581_cap ? A352581_cap * 2 : 1024;
				A352581_terms = (uint64_t *)realloc(A352581_terms, sizeof(uint64_t) * (size_t)A352581_cap);
			}
			A352581_terms[A352581_count++] = lo + i;
		}
	}
	A352581_next = hi;
}

seq_t a(idx_t n)
{
	while ((uint64_t)n > A352581_count) A352581_segment();
	return (seq_t)A352581_terms[n - 1];
}
