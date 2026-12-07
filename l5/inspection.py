import logging
from warehouse_support import face_before_deadline, walk_to, deadline_for, require_time
from robot import RobotController

logger = logging.getLogger(__name__)

def find_target(marks, tag):
    for mark in marks:
        # TODO 1: 셀 14처럼 mark의 "id"와 tag가 같은지 비교한다. False를 그 식으로 바꾼다.
        if mark["kind"] == "rack_tag" and False:
            return mark
    return None

def inspect_target(bot, target, seen, *, deadline=None):
    """정지 상태, 지도에서 지정한 선반 방향에 맞춘 후 실제 표식을 확인한다."""
    tag = target["tag"]
    if tag in seen:
        return False
    face_before_deadline(bot, target["heading"], deadline if deadline is not None else bot.time + 25)
    mark = find_target(bot.camera.read(), tag)
    if mark is None or not 0.5 <= mark["distance"] <= 0.8 or abs(mark["bearing"]) > 15:
        return False
    bot.stop()
    # TODO 2: 셀 14처럼 add로 방금 검사한 tag를 집합 seen에 넣는다. pass를 바꾼다.
    pass
    print(f"INSPECT {tag}")
    logger.info("INSPECT %s", tag)
    return True

def solve(device, task):
    bot = device
    robot = RobotController(bot)
    target = task["targets"][0]
    deadline = deadline_for(bot, task, 60)
    seen = set()
    try:
        walk_to(bot, task["nodes"][target["node"]], deadline=deadline)
        ok = inspect_target(bot, target, seen, deadline=deadline)
        require_time(bot, deadline)
        return {"status": "ok" if ok else "not_found", "inspected": sorted(seen)}
    finally:
        robot.stop()
