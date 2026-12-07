import logging
from warehouse_support import follow_visit, check_budget, deadline_for, require_time

logger = logging.getLogger(__name__)

def choose(marks, pending):
    valid = [m for m in marks if m["kind"] == "rack_tag" and m["id"] in pending
             and 0.5 <= m["distance"] <= 0.8 and abs(m["bearing"]) <= 15]
    if not valid:
        return None
    return valid[0]  # 순서대로 첫 표식만 선택

def solve(device, task):
    # 여러 검사 지점까지 정상 통로로 가는 경로를 제공한다. 주어진 경로를 따라간다.
    pending = {t["tag"] for t in task["targets"]}
    seen = []
    deadline = deadline_for(device, task, 300)
    try:
        for stop in task["stops"]:
            follow_visit(device, task, stop, deadline)
            for _ in range(task["frames"]):
                mark = choose(device.camera.read(), pending)
                if mark is not None:
                    tag = mark["id"]
                    pass  # 완료한 ID가 후보에 계속 남음
                    seen.append(tag)
                    print(f"INSPECT {tag}")
                    logger.info("INSPECT %s", tag)
                check_budget(device, deadline)
                device.wait(0.1)
            require_time(device, deadline)
        return {"inspected": seen, "remaining": sorted(pending),
                "choice": (choose(task["choice_frame"], set(task["choice_ids"])) or {}).get("id")}
    finally:
        device.stop()
