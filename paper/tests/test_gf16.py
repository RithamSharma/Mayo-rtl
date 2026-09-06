import itertools

import pytest

from model.gf16 import ELEMENTS, add, inv, mul, pack, unpack, vec_add, vec_mac


FIELD = range(16)


@pytest.mark.parametrize("lhs,rhs", itertools.product(FIELD, repeat=2))
def test_product_is_closed(lhs: int, rhs: int) -> None:
    assert 0 <= mul(lhs, rhs) < 16


def test_all_products_are_commutative_and_have_identities() -> None:
    for lhs, rhs in itertools.product(FIELD, repeat=2):
        assert mul(lhs, rhs) == mul(rhs, lhs)
        assert mul(lhs, 0) == 0
        assert mul(lhs, 1) == lhs
        assert add(lhs, rhs) == lhs ^ rhs


def test_every_nonzero_element_has_inverse() -> None:
    assert inv(0) == 0
    for value in range(1, 16):
        assert mul(value, inv(value)) == 1


def test_distributive_law_exhaustively() -> None:
    for a, b, c in itertools.product(FIELD, repeat=3):
        assert mul(a, add(b, c)) == add(mul(a, b), mul(a, c))


def test_pack_order_and_round_trip() -> None:
    elements = list(range(16)) * 4
    word = pack(elements)
    assert word & 0xF == 0
    assert (word >> 4) & 0xF == 1
    assert (word >> (4 * 63)) & 0xF == 15
    assert unpack(word) == elements


def test_vector_operations() -> None:
    lhs_elements = [index & 0xF for index in range(ELEMENTS)]
    rhs_elements = [15 - (index & 0xF) for index in range(ELEMENTS)]
    acc_elements = [(3 * index) & 0xF for index in range(ELEMENTS)]
    lhs = pack(lhs_elements)
    rhs = pack(rhs_elements)
    accumulator = pack(acc_elements)

    assert unpack(vec_add(lhs, rhs)) == [a ^ b for a, b in zip(lhs_elements, rhs_elements)]
    assert unpack(vec_mac(lhs, rhs, accumulator)) == [
        acc ^ mul(a, b) for a, b, acc in zip(lhs_elements, rhs_elements, acc_elements)
    ]


@pytest.mark.parametrize("invalid", [-1, 16, 99])
def test_invalid_field_values_are_rejected(invalid: int) -> None:
    with pytest.raises(ValueError):
        mul(invalid, 1)

