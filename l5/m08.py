from sensors import Sensor, Lidar, Imu, Ultrasonic

def solve(device, task):
    names = task["names"]
    ports = task["ports"]
    distance = task["ultrasonic_distance"]
    sensors = [
        Lidar(names[0], ports[0], device.lidar),
        Imu(names[1], ports[1], device.imu),
        Ultrasonic(names[2], ports[2], distance),
    ]
    readings = {}
    for s in sensors:
        s.connect()
        # TODO 3: 셀 10처럼 센서 s의 read()를 호출해 value에 담는다.
        value = None
        readings[s.name] = value
        print(f"READ {s.name}")
    return {"readings": readings,
            "connected": [s.is_connected for s in sensors],
            "ports": [s.port for s in sensors]}
