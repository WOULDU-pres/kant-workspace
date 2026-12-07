"""제공 모듈: 지도 좌표, 안전 센서, 0.1초 이내의 이동 구간."""
import math
from robot_utils.motion import forward, turn
from robot_utils.kinematics import angle_delta_deg

DT = 0.1

class BlockedEdge(RuntimeError):
    pass

class UnsafeScan(RuntimeError):
    pass

class NoRoute(RuntimeError):
    pass

def edge_key(a, b):
    return tuple(sorted((a, b)))

def front_clearance(bot):
    """+inf는 미검출, NaN/0/음수/길이 오류는 정지 사유."""
    scan = bot.lidar.read()
    if not isinstance(scan, list) or len(scan) != 360:
        raise UnsafeScan("LiDAR 길이 오류")
    distances = [scan[i] for i in list(range(31)) + list(range(330, 360))]
    if any(math.isnan(d) or d <= 0 for d in distances):
        raise UnsafeScan("LiDAR 유효하지 않은 거리")
    return min(distances)

def face(bot, heading):
    """정지 상태에서 절대 heading을 향하도록 제자리 회전."""
    return turn(bot, angle_delta_deg(heading, bot.odometry[2]))

def check_budget(bot, deadline):
    if bot.time + DT > deadline + 1e-8:
        raise TimeoutError("임무 시간 초과")

def face_before_deadline(bot, heading, deadline):
    delta = angle_delta_deg(heading, bot.odometry[2])
    turn_ticks = math.ceil(abs(math.radians(delta))*bot.wheel_separation/(2*0.08*DT)-1e-9)
    if bot.time + turn_ticks*DT > deadline + 1e-8:
        raise TimeoutError("회전 시간 부족")
    face(bot, heading)

def walk_to(bot, xy, *, speed=0.20, clearance=0.35, deadline, on_block=None):
    """직선 구간을 짧게 나누어 이동. on_block은 안전 확인 후 복귀해야 한다."""
    x, y, _ = bot.odometry
    dx, dy = xy[0]-x, xy[1]-y
    distance = math.hypot(dx, dy)
    if distance <= 0.025:
        return
    # turn의 최대 시간보다 실제 회전 예상 시간이 작아도 전후 deadline을 확인한다.
    check_budget(bot, deadline)
    heading = math.degrees(math.atan2(dy, dx))
    face_before_deadline(bot, heading, deadline)
    while True:
        x, y, _ = bot.odometry
        remaining = math.hypot(xy[0]-x, xy[1]-y)
        if remaining <= 0.025:
            break
        check_budget(bot, deadline)
        desired = math.degrees(math.atan2(xy[1]-y, xy[0]-x))
        if abs(angle_delta_deg(desired, bot.odometry[2])) > 1.0:
            face_before_deadline(bot, desired, deadline)
            check_budget(bot, deadline)
        # 목표 뒤에 벽이 있을 때도 전방 여유 거리를 확인하고 이동한다.
        # 맵 fixture는 정규 경로 전체에서 이 여유 거리를 만족해야 한다.
        d = front_clearance(bot)
        if d < clearance:
            bot.stop()
            if on_block is None:
                raise BlockedEdge("전방 통로 차단")
            on_block(bot, deadline)
            continue
        # M05 forward의 내부 허용오차 0.002m보다 큰 이동 구간만 요청한다.
        step = min(speed*DT, remaining)
        forward(bot, step, speed=speed, timeout=DT)
    bot.stop()

def follow_edge(bot, nodes, a, b, **kwargs):
    if math.dist(bot.odometry[:2], nodes[a]) > 0.08:
        raise RuntimeError("간선 출발 노드 불일치")
    walk_to(bot, nodes[b], **kwargs)

def follow_visit(bot, task, stop, deadline):
    """C11/C12: 제공된 합법 간선 순서를 따라 검사 위치까지 이동."""
    via = stop["via"]
    if not via or via[-1] != stop["node"]:
        raise ValueError("잘못된 검사 지점 경로")
    blocked = {edge_key(*e) for e in task["blocked_edges"]}
    for a, b in zip(via, via[1:]):
        if b not in task["edges"][a] or edge_key(a, b) in blocked:
            raise ValueError("잘못된 경로 간선")
        follow_edge(bot, task["nodes"], a, b, deadline=deadline)
    if math.dist(bot.odometry[:2], task["nodes"][stop["node"]]) > 0.08:
        raise RuntimeError("검사 노드 불일치")
    face_before_deadline(bot, stop["heading"], deadline)

def deadline_for(bot, task, default):
    return bot.time + float(task["limits"].get("max_time_s", default))

def require_time(bot, deadline):
    if bot.time > deadline + 1e-8:
        raise TimeoutError("임무 시간 초과")
