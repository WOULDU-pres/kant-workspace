from collections import deque

class SensorBuffer:
    _shared = deque()

    def __init__(self, size):
        if size < 1:
            raise ValueError("size는 양의 정수")
        self._values = self._shared  # 두 인스턴스가 공유하고 길이 제한도 없음

    def push(self, value):
        self._values.append(value)

    @property
    def mean(self):
        return sum(self._values) / len(self._values) if self._values else 0.0

    def __len__(self):
        return len(self._values)

def solve(device, task):
    a, b = [SensorBuffer(n) for n in task["sizes"]]
    max_a = max_b = 0
    for va, vb in zip(task["a"], task["b"], strict=True):
        a.push(va)
        b.push(vb)
        max_a = max(max_a, len(a))
        max_b = max(max_b, len(b))
    return {"max_lengths": [max_a, max_b], "lengths": [len(a), len(b)],
            "means": [a.mean, b.mean]}
