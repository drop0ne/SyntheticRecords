"""Deterministic synthetic records by index. No global generator state."""
TERMS = (
    ("red","amber","blue","green","silver","gray","white","gold"),
    ("fox","deer","owl","hawk","hare","otter","bear","wolf"),
    ("visits","crosses","leaves","sees","finds","enters","nears","explores"),
    ("lake","hill","grove","field","river","valley","forest","meadow"),
)


def record(seed: int, index: int) -> str:
    if any(type(k) is not int or not 0 <= k < 2**32 for k in (seed, index)):
        raise ValueError("seed and index must be unsigned 32-bit integers")
    state = (seed + 2654435761 * index) & 0xffffffff
    result = []
    for words in TERMS:
        state = (1664525 * state + 1013904223) & 0xffffffff
        result.append(words[state >> 29])
    return " ".join(result) + "."
