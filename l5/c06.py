import importlib
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

def solve(device, task):
    # 실험용 폴더 생성·정리 부분은 제공 코드입니다.
    with TemporaryDirectory(prefix="kant_c06_") as folder:
        path = Path(folder) / "c06_probe.py"
        name = "c06_probe"
        previous = sys.modules.pop(name, None)
        sys.path.insert(0, folder)
        try:
            path.write_text(f"def convert(x):\n    return x * {task['old_scale']!r}\n", encoding="utf-8")
            importlib.invalidate_caches()
            import c06_probe
            from c06_probe import convert
            old = [convert(x) for x in task["readings"]]
            path.write_text(f"def convert(x):\n    return x * {task['new_scale']!r}\n# version two, changed file size\n", encoding="utf-8")
            importlib.invalidate_caches()
            importlib.reload(c06_probe)
            updated = [convert(x) for x in task["readings"]]  # 오래된 이름
            return {"old": old, "updated": updated}
        finally:
            sys.path.remove(folder)
            sys.modules.pop(name, None)
            if previous is not None:
                sys.modules[name] = previous
