import csv
import math
from pathlib import Path
from itertools import islice
from contextlib import closing

def iter_valid(path):
    with Path(path).open("r", encoding="utf-8", newline="") as file:
        rows = list(csv.DictReader(file))  # 모든 행을 미리 읽음
        for row in rows:
            try:
                t, d = float(row["time"]), float(row["distance"])
            except (ValueError, TypeError, KeyError):
                continue
            if math.isfinite(t) and t >= 0 and math.isfinite(d) and d > 0:
                yield (t, d)

def solve(device, task):
    with closing(iter_valid(task["path"])) as stream:
        first = list(islice(stream, 10))
    count, total = 0, 0.0
    for _, distance in iter_valid(task["path"]):
        count += 1
        total += distance
    return {"first": first, "count": count, "sum": total}
