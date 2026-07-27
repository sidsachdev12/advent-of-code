# Dial starts at 50
# L -> Smaller numbers
# R -> Bigger numbers
# 0 - 99 (continous)

# Goal -> Count the number of times 0 was reached.

from typing import Tuple

def get_rotations(file:str):
  rotations = []
  with open(file, 'r') as f:
    for line in f:
      if line[-2:] == '\n':
        rotations.append(line[:-2])
      else:
        rotations.append(line)

  return rotations

class Safe:
  def __init__(self, rotations) -> None:
    self.rotations = rotations
    self.pos = 50

  def get_rotation(self, rotation:str) -> Tuple[str, int]:
    return (rotation[0], int(rotation[1:]))

  def get_next_code(self, rotation: str):
    side, num = self.get_rotation(rotation)

    if side == 'L':
      self.pos = (100 + self.pos - num) % 100
    else:
      self.pos = (100 + self.pos + num) % 100

  def crack_the_safe(self) -> int:
    cnt = 0

    for rotation in self.rotations:
      self.get_next_code(rotation)
      # print(self.pos)
      if self.pos == 0:
        cnt += 1

    return cnt


if __name__ == "__main__":
  rotations = get_rotations("2025/day1/input2.txt")
  safe = Safe(rotations)
  print(safe.crack_the_safe())