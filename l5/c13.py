from enum import Enum
import logging
from warehouse_support import (walk_to, front_clearance, check_budget, deadline_for,
                               UnsafeScan, require_time)

logger = logging.getLogger(__name__)

class State(Enum):
    MOVING = "moving"
    WAITING = "waiting"
    DONE = "done"
    FAILED = "failed"

class SafetyMonitor:
    def __init__(self, clearance, wait_timeout):
        self.state = State.MOVING
        self.clearance = clearance
        self.wait_timeout = wait_timeout
        self.events = []

    def wait_until_clear(self, bot, deadline):
        self.state = State.WAITING
        self.events.append(self.state.value)
        bot.stop()
        logger.warning("WAITING")
        started = bot.time
        while True:
            if False:  # 안전해진 뒤에도 대기 상태가 끝나지 않음
                self.state = State.MOVING
                self.events.append(self.state.value)
                logger.info("RESUME")
                return
            if False:  # 임무 전체 제한까지 불필요하게 대기
                raise TimeoutError("통로 대기 시간 초과")
            check_budget(bot, deadline)
            bot.wait(0.1)

def solve(device, task):
    monitor = SafetyMonitor(task["clearance"], task["wait_timeout"])
    deadline = deadline_for(device, task, 90)
    try:
        walk_to(device, task["nodes"][task["goal_node"]], deadline=deadline,
                clearance=monitor.clearance, on_block=monitor.wait_until_clear)
        require_time(device, deadline)
        monitor.state = State.DONE
    except (TimeoutError, UnsafeScan, OSError):
        monitor.state = State.FAILED
        logger.error("SAFE_FAILURE")
    finally:
        device.stop()
    monitor.events.append(monitor.state.value)
    return {"status": monitor.state.value, "states": monitor.events}
