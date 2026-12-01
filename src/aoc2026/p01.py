from typing import List
from collections import Counter
from operator import mul
from functools import reduce
from .answer import Answer


def solve(lines: List[str]) -> Answer:
  """
  >>> solve(['57', '57', '55', '57', '76', '78', '57', '45', '43', '78', '43', '76', '43', '78', '57', '45', '57', '76', '43', '43', '76'])
  Answer(part_one=186276, part_two=193050)
  """
  c = Counter((int(l) for l in lines))
  all = c.most_common()
  top = [x[0] for x in all[:3]]
  bottom = [x[0] for x in all[-3:]]

  return Answer(reduce(mul, top, 1), reduce(mul, bottom, 1))
