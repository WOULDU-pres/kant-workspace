import math

def front_min(scan):
    """전방 ±30도에서 유효한 최단 거리(m). 없으면 None."""
    valid = []
    for angle, distance in enumerate(scan):
        if (angle <= 30 or angle >= 330) and math.isfinite(distance) and distance > 0:
            valid.append(distance)
    if not valid:
        return None
    return min(valid)

def membership_results(size, queries):
    """list와 set에서 같은 포함 검사 결과를 반환한다."""
    ids_list = list(range(size))
    # TODO 1: 셀 23처럼 set의 괄호 안에 ids_list를 넣어 목록을 집합으로 바꾼다.
    ids_set = set()
    return {"list": [q in ids_list for q in queries],
            "set": [q in ids_set for q in queries]}

def solve(device, task):
    bot = device
    sample_count = task["sample_count"]
    sample_period_s = task["sample_period_s"]
    turn_speed = task["turn_speed"]
    membership_size = task["membership_size"]
    queries = task["queries"]
    # TODO 2: 셀 29처럼 tuple의 괄호 안에 출발 위치 bot.odometry를 넣어 home에 저장한다.
    home = tuple()
    recent = []
    latest = {}
    seen_ids = set()
    for step in range(sample_count):
        scan = bot.lidar.read()
        imu = bot.imu.read()
        marks = bot.camera.read()
        distance = front_min(scan)
        # TODO 3: 셀 6의 append처럼 recent의 끝에 이번 거리 distance를 추가한다.
        pass
        if len(recent) > 10:
            recent.pop(0)
        # TODO 4: 셀 10처럼 latest의 "lidar" 키에 이번 거리 distance를 저장한다.
        latest["lidar"] = None
        latest["imu_yaw"] = imu["yaw"]
        latest["battery"] = bot.battery
        for mark in marks:
            marker_id = mark["id"]
            # TODO 5: 셀 12처럼 집합 seen_ids의 add를 쓴다. 괄호 안에는 변수 marker_id를 넣는다.
            pass
        # 마지막 측정 후에는 움직이지 않는다.
        if step + 1 < sample_count:
            bot.drive_wheels(turn_speed, -turn_speed, duration=sample_period_s)
    bot.stop()
    return {"home": home, "recent": recent, "latest": latest,
            "seen_ids": seen_ids,
            "membership": membership_results(membership_size, queries)}
