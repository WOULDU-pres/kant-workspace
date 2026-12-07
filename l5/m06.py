from robot_utils.motion import drive, forward, turn
from robot_utils.safety import compute_stop_distance
from robot_utils.logs import add_reading

def solve(device, task):
    if task["action"] == "logs":
        values = task["log_values"]
        a = add_reading(values[0])
        b = add_reading(values[1])
        c = add_reading(values[2])
        explicit = []
        reused = add_reading(values[0], explicit)
        add_reading(values[1], explicit)
        return {"logs": [a, b, c], "explicit": explicit, "same": reused is explicit}
    return _motion_case(device, task)

def _motion_case(device, task):
    bot = device
    action = task["action"]
    if action == "drive":
        drive(bot, task["left"], task["right"], task["duration"])
        return {"odometry": bot.odometry}
    if action == "forward":
        return {"distance": forward(bot, task["distance"], task["speed"], task["timeout"])}
    if action == "turn":
        angles = []
        for index, angle in enumerate(task["angles"]):
            print(f"TURN_BEGIN {index}")
            angles.append(turn(bot, angle, task["turn_speed"], task["timeout"]))
            print(f"TURN_END {index}")
        return {"angles": angles}
    if action == "stop_distance":
        return {"values": [compute_stop_distance(v, a) for v, a in task["stop_tests"]]}
    if action == "guard":
        rejected = 0
        print("GUARD_INVALID_BEGIN")
        for bad in task["invalid_speeds"]:
            try:
                forward(bot, 0.3, bad)
            except ValueError:
                rejected += 1
        print("GUARD_TIMEOUT_BEGIN")
        timed_out = False
        try:
            forward(bot, task["timeout_distance"], task["timeout_speed"], task["short_timeout"])
        except TimeoutError:
            timed_out = True
        print("GUARD_END")
        return {"rejected": rejected, "timed_out": timed_out}
    raise ValueError("알 수 없는 action")
