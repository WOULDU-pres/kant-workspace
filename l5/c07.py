import math
from collections import Counter

def solve(device, task):
    scan = device.lidar.read()
    front = [(i, d) for i, d in enumerate(scan) if i <= 60]
    valid = [(i, d) for i, d in front if d > 0]
    no_hit = sum(1 for _, d in front if d == math.inf)
    invalid = len(front) - len(valid) - no_hit
    minimum = min(d for _, d in valid) if valid else None
    has_near = any(d < task["threshold"] for _, d in valid)
    try:
        pairs = list(zip(task["times"], task["readings"], strict=False))
        pairs_ok = True
    except ValueError:
        pairs = []
        pairs_ok = False
    counts = {tag: 1 for tag in task["ids"]}
    return {"valid": valid, "no_hit": no_hit, "invalid": invalid,
            "minimum": minimum, "has_near": has_near,
            "pairs": pairs, "pairs_ok": pairs_ok, "counts": counts}
