from dataclasses import asdict
from robot_data import Vector2, SensorBuffer, RobotState
from sensors import Lidar, Imu, Ultrasonic

def solve(device, task):
    a, b = Vector2(*task["a"]), Vector2(*task["b"])
    plus, minus = a+b, a-b
    buffers = [SensorBuffer(n) for n in task["sizes"]]
    history = []
    for value in task["values"]:
        for buf in buffers:
            buf.push(value)
        history.append([(len(buf), buf.mean) for buf in buffers])
    x, y, heading = device.odometry
    state = RobotState(x, y, heading, device.battery)
    lidar = Lidar("front", "virtual", device.lidar)
    imu = Imu("body", "virtual", device.imu)
    ultra = Ultrasonic("test", "virtual", task["ultrasonic"])
    for s in (lidar, imu, ultra):
        s.connect()
    return {"plus": (plus.x, plus.y), "minus": (minus.x, minus.y),
            "norm": abs(a), "repr": repr(a), "equal": a == Vector2(*task["a"]),
            "different": a == b, "foreign_equal": a == (a.x, a.y),
            "history": history, "state": asdict(state),
            "state_equal": state == RobotState(x, y, heading, device.battery),
            "default_battery": RobotState(0, 0, 0).battery,
            "sensor_values": [lidar.read(), imu.read(), ultra.read()]}
