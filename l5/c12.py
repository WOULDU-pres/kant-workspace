from functools import wraps
import logging
from warehouse_support import follow_visit, check_budget, deadline_for, require_time
from inspection import find_target

logger = logging.getLogger(__name__)

def event_log(handler):
    @wraps(handler)
    def wrapped(tag):
        result = handler(tag)
        logger.info("CALLBACK %s", tag)
        logger.info("CALLBACK %s", tag)  # 중복
        return result
    return wrapped

class EventBus:
    def __init__(self):
        self._handlers = []
        self._seen = set()

    def subscribe(self, handler):
        self._handlers.append(handler)

    def emit(self, tag):
        for handler in self._handlers[:1]:
            handler(tag)  # 첫 처리기만 실행하며 중복도 제거하지 않음

def run_inspection(bot, task, on_inspect):
    """이 함수는 이벤트 처리를 콜백에 맡긴다."""
    deadline = deadline_for(bot, task, 180)
    try:
        for stop in task["stops"]:
            follow_visit(bot, task, stop, deadline)
            for _ in range(task["frames"]):
                mark = find_target(bot.camera.read(), stop["tag"])
                if mark and 0.5 <= mark["distance"] <= 0.8 and abs(mark["bearing"]) <= 15:
                    on_inspect(mark["id"])
                check_budget(bot, deadline)
                bot.wait(0.1)
            require_time(bot, deadline)
    finally:
        bot.stop()

def solve(device, task):
    output, audit = [], []
    bus = EventBus()
    @event_log
    def record(tag):
        output.append(task["prefix"] + tag)
    def audit_tag(tag):
        audit.append(tag)
        print(f"INSPECT {tag}")
    bus.subscribe(record)
    bus.subscribe(audit_tag)
    run_inspection(device, task, bus.emit)
    return {"output": output, "audit": audit}
