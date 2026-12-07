from dataclasses import dataclass
import math

class Vector2:
    def __init__(self, x: float, y: float) -> None:
        self.x, self.y = x, y

    def __add__(self, other: "Vector2") -> "Vector2":
        return Vector2(self.x + other.x, self.y + other.y)

    def __sub__(self, other: "Vector2") -> "Vector2":
        return Vector2(self.x - other.x, self.y - other.y)

    def __abs__(self) -> float:
        return math.hypot(self.x, self.y)

    def __repr__(self) -> str:
        return f"Vector2({self.x:.2f}, {self.y:.2f})"

    def __eq__(self, other: object) -> bool:
        if not isinstance(other, Vector2):
            return NotImplemented
        # TODO 1: 셀 25처럼 self와 other의 x끼리, y끼리 ==로 비교하고 두 식을 and로 잇는다.
        return False

class SensorBuffer:
    def __init__(self, size: int) -> None:
        if size < 1:
            raise ValueError("size는 양의 정수입니다.")
        self._size = size
        self._values: list[float] = []

    def push(self, value: float) -> None:
        self._values.append(value)
        if len(self._values) > self._size:
            self._values.pop(0)

    @property
    def mean(self) -> float:
        if not self._values:
            return 0.0
        # TODO 2: 셀 10처럼 self._values의 합을 개수로 나눈다. return 뒤의 0.0을 그 식으로 바꾼다.
        return 0.0

    def __len__(self) -> int:
        return len(self._values)

@dataclass
class RobotState:
    x: float
    y: float
    heading: float
    battery: float = 100.0
