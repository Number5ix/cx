#pragma once

/// @file lcg.h
/// @brief Simple linear congruential pseudo-random number generator
///
/// Basic LCG implementation for situations where simplicity and minimal state
/// are more important than statistical quality. For most applications, prefer
/// the PCG generator which offers superior quality with comparable performance.

#include <cx/cx.h>

CX_C_BEGIN

/// @defgroup lcg Linear Congruential Generator (LCG)
/// @ingroup rng
/// @{
///
/// A basic linear congruential generator (LCG) using the modulus 2^31 - 1, the
/// Mersenne prime M31, together with the multiplier and increment from the
/// example `rand()` implementation given in the C standard:
///
///     state = (state * 1103515245 + 12345) mod (2^31 - 1)
///
/// **Characteristics:**
/// - Extremely simple and fast (single multiply-add-reduce operation)
/// - Minimal state (only 32 bits)
/// - Fully inline implementation with no function call overhead
/// - Full period: 2147483646 values, one less than the modulus, so every
///   seed other than the one noted below visits every value the generator can
///   produce before repeating
/// - Poor statistical quality compared to modern PRNGs like PCG; the output is
///   the entire state, so unlike a power-of-two LCG the low bits are not
///   systematically worse than the high ones, but the lattice structure of an
///   LCG is still present and trivially predictable
///
/// **Period and the one degenerate seed:**
///
/// 1103515245 is a primitive root modulo 2^31 - 1, so the recurrence above has
/// period exactly 2147483646 for every seed except 1934915413. That value is
/// the fixed point of the recurrence, and a generator seeded with it returns
/// 1934915413 forever. No other seed is a fixed point.
///
/// **When to use:**
/// - Extremely constrained environments where 32 bits of state is critical
/// - Jitter where the only requirement is that successive values differ, such
///   as the randomized backoff in aspin.h
/// - Educational purposes or algorithm prototyping
///
/// **When NOT to use:**
/// - Simulations requiring good statistical properties
/// - Security or cryptographic applications (never!)
/// - Any situation where PCG or another quality PRNG can be used
///
/// @note For better random number generation with excellent performance,
///       use the PCG generator instead (see pcg.h).
///
/// Example:
/// @code
///   uint32 state = 12345;  // Any value works; 0 is a valid seed
///   int32 val = lcgRandom(&state);  // Generate random value [0..LCG_MAX]
/// @endcode

/// Maximum value that can be returned by lcgRandom()
///
/// The LCG generates values in the range [0..LCG_MAX] inclusive.
/// This value is 0x7FFFFFFE (2147483646), one less than the modulus of the
/// generator, so a result of the reduction always fits in an int32 without
/// further adjustment.
#define LCG_MAX (0x7ffffffe)

/// int32 lcgRandom(uint32 *state)
///
/// Generates the next pseudo-random number in the LCG sequence
///
/// Updates the state and returns a random integer in the range [0..LCG_MAX].
/// The state is modified in place using the formula:
///
///     state = (state * 1103515245 + 12345) mod (LCG_MAX + 1)
///
/// Any uint32 is a valid seed, including 0; a seed larger than LCG_MAX is
/// reduced by the first call. Different initial values produce different
/// sequences. See the group documentation above for the single seed that
/// produces a constant sequence.
///
/// @param state Pointer to the 32-bit state variable (modified in place)
/// @return Random int32 value in range [0..LCG_MAX]
_meta_inline int32 lcgRandom(_Inout_ uint32* state)
{
    // The product is taken in 64 bits deliberately. It does not fit in 32, and truncating it
    // before the reduction does not merely lose precision: the sequence collapses into a cycle
    // a few thousand values long instead of visiting the full period, which is what a uint32
    // state and the documentation above both promise. The largest product possible here,
    // 1103515245 * UINT32_MAX + 12345, is under 4.8e18 and so still fits in a uint64.
    *state = (uint32)(((uint64)*state * 1103515245 + 12345) % ((uint64)LCG_MAX + 1));
    return (int32)*state;
}

/// @}  // end of lcg group

CX_C_END
