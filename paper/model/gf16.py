"""Reference GF(16) arithmetic for the PAPER_2024 MAYO profile.

This model favors direct polynomial arithmetic over mirroring the RTL shift
algorithm, reducing the chance that model and hardware share the same bug.
"""

from __future__ import annotations

ELEMENT_BITS = 4
ELEMENTS = 64
PACKED_BITS = ELEMENT_BITS * ELEMENTS
MODULUS = 0b1_0011  # x^4 + x + 1


def _validate_nibble(value: int) -> None:
    if not 0 <= value < 16:
        raise ValueError(f"GF(16) element must be a nibble, got {value}")


def add(lhs: int, rhs: int) -> int:
    """Add two field elements."""
    _validate_nibble(lhs)
    _validate_nibble(rhs)
    return lhs ^ rhs


def mul(lhs: int, rhs: int) -> int:
    """Multiply polynomials and reduce the result modulo x^4+x+1."""
    _validate_nibble(lhs)
    _validate_nibble(rhs)
    polynomial = 0
    for rhs_bit in range(4):
        if (rhs >> rhs_bit) & 1:
            polynomial ^= lhs << rhs_bit

    for degree in range(6, 3, -1):
        if (polynomial >> degree) & 1:
            polynomial ^= MODULUS << (degree - 4)
    return polynomial


def pow_element(base: int, exponent: int) -> int:
    """Raise a field element to a non-negative integer power."""
    _validate_nibble(base)
    if exponent < 0:
        raise ValueError("exponent must be non-negative")
    result = 1
    factor = base
    remaining = exponent
    while remaining:
        if remaining & 1:
            result = mul(result, factor)
        factor = mul(factor, factor)
        remaining >>= 1
    return result


def inv(value: int) -> int:
    """Return value^-1, using zero-to-zero as the hardware convention."""
    _validate_nibble(value)
    return 0 if value == 0 else pow_element(value, 14)


def pack(elements: list[int]) -> int:
    """Pack element zero into the least-significant nibble."""
    if len(elements) != ELEMENTS:
        raise ValueError(f"expected {ELEMENTS} elements, got {len(elements)}")
    word = 0
    for index, element in enumerate(elements):
        _validate_nibble(element)
        word |= element << (ELEMENT_BITS * index)
    return word


def unpack(word: int) -> list[int]:
    """Unpack a 256-bit word into 64 field elements."""
    if not 0 <= word < (1 << PACKED_BITS):
        raise ValueError("packed vector does not fit in 256 bits")
    return [(word >> (ELEMENT_BITS * index)) & 0xF for index in range(ELEMENTS)]


def vec_add(lhs: int, rhs: int) -> int:
    """Add packed vectors; field addition is bitwise XOR."""
    unpack(lhs)
    unpack(rhs)
    return lhs ^ rhs


def vec_mac(lhs: int, rhs: int, accumulator: int) -> int:
    """Compute accumulator[i] + lhs[i]*rhs[i] for all 64 elements."""
    lhs_elements = unpack(lhs)
    rhs_elements = unpack(rhs)
    acc_elements = unpack(accumulator)
    return pack(
        [add(acc, mul(a, b)) for a, b, acc in zip(lhs_elements, rhs_elements, acc_elements)]
    )

