from collections import Counter
from math import prod

from .answer import Answer


def solve(lines: list[str]) -> Answer:
    """
    >>> solve(['57', '57', '55', '57', '76', '78', '57', '45', '43', '78', '43', '76', '43', '78', '57', '45', '57', '76', '43', '43', '76'])
    Answer(part_one=186276, part_two=193050)
    """
    counts = Counter(map(int, lines))
    by_freq = [n for n, _ in counts.most_common()]

    return Answer(prod(by_freq[:3]), prod(by_freq[-3:]))
