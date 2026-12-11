// A same-file definition deliberately disagrees with the recorder. A PASS
// proves that body calls reach the strong recorder after object redirection.
#include <stdint.h>
#include <psxsdk/inline_c.h>

uint32_t dt_fixture_callee(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {
    return a ^ b ^ c ^ d ^ e ^ f ^ 0xBAD;
}

uint32_t dt_fixture_body(uint32_t x) {
    uint32_t first = dt_fixture_callee(x, 2, 3, 4, 5, 6);
    return first + dt_fixture_callee(7, 8, 9, 10, 11, 12);
}

// Exercise every native SDK spelling through the production macros.
uint32_t dt_fixture_lzcr(uint32_t value, unsigned variant) {
    uint32_t result;
    gte_ldlzc(value);
    switch (variant) {
    case 0:
        gte_stLZCR(result);
        break;
    case 1:
        gte_readLZCR(result);
        break;
    default:
        gte_readLZCR_w(result);
        break;
    }
    return result;
}
