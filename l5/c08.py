import logging
from robot import RobotController

logger = logging.getLogger(__name__)

def solve(device, task):
    robot = RobotController(device)
    count = 0
    try:
        robot.set_wheels(task["left"], task["right"])
        for _ in range(task["samples"]):
            device.wait(0.1)
            robot.lidar.read()
            count += 1
        return {"status": "ok", "count": count}
    except (OSError, TimeoutError):
        logger.error("SENSOR_ERROR")
        return {"status": "sensor_error", "count": count}
    finally:
        pass  # 정리 코드를 작성해야 하는 자리
