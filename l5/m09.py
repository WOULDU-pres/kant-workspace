from robot import RobotController

def solve(device, task):
    robot = RobotController(device)
    mode = task["mode"]
    if mode == "guard":
        rejected = []
        for left, right in task["invalid_pairs"]:
            try:
                robot.set_wheels(left, right)
            except ValueError:
                rejected.append(True)
            else:
                rejected.append(False)
        robot.stop()
        return {"rejected": rejected}
    if mode == "move":
        distance = robot.forward(task["distance"], task["speed"])
        angle = robot.turn(task["angle"])
        return {"distance": distance, "angle": angle}
    try:
        data = robot.sample_motion(task["left"], task["right"], task["samples"])
        return {"status": "ok", "count": len(data)}
    except (OSError, TimeoutError):
        return {"status": "sensor_error"}
