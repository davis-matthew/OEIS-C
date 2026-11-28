/*
 * A104662  Position of 2n in A105692.
 * https://oeis.org/A104662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Compute the first 95 terms of A105692 greedily (each
 *            term is the least unused c >= 1 with p(k)*p(k+1)+c prime). Then
 *            list the positions of the even values 2, 4, 6, ... in order of
 *            value, skipping any even value that does not occur within those
 *            95 terms. This matches the OEIS data, which l...
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

#define A104662_M 95

static bool A104662_ready = false;
static size_t A104662_pos[A104662_M + 1];
static size_t A104662_cnt = 0;

static void A104662_init(void)
{
    uint64_t primes[200];
    size_t pc = 0;
    bool comp[1201];
    uint64_t vals[A104662_M + 1];
    bool used[4096];
    uint64_t maxv = 0;
    size_t i, j, k;

    if (A104662_ready) return;
    A104662_ready = true;

    for (i = 0; i <= 1200; ++i) comp[i] = false;
    for (i = 2; i <= 1200 && pc < 200; ++i) {
        if (!comp[i]) {
            primes[pc++] = (uint64_t)i;
            for (j = i * i; j <= 1200; j += i) comp[j] = true;
        }
    }
    for (i = 0; i < 4096; ++i) used[i] = false;

    for (k = 1; k <= A104662_M; ++k) {
        uint64_t prod = primes[k - 1] * primes[k];
        uint64_t c;
        for (c = 1; c < 4096; ++c) {
            if (used[c]) continue;
            if (is_prime_u64(prod + c)) break;
        }
        used[c] = true;
        vals[k] = c;
        if (c > maxv) maxv = c;
    }

    A104662_cnt = 0;
    for (uint64_t v = 2; v <= maxv; v += 2) {
        for (k = 1; k <= A104662_M; ++k) {
            if (vals[k] == v) {
                A104662_pos[A104662_cnt++] = k;
                break;
            }
        }
    }
}

seq_t a(idx_t n)
{
    A104662_init();
    if (n == 0 || n > (idx_t)A104662_cnt) return (seq_t)0;
    return (seq_t)A104662_pos[(size_t)n - 1];
}
