import math
from .kinematics import angle_delta_deg

DT = 0.1
MAX_SPEED = 0.22
DIST_TOL = 0.002
ANGLE_TOL = 0.5

def _steps(speed, timeout):
    if not math.isfinite(speed) or not 0.01 <= speed <= MAX_SPEED:
        raise ValueError("speed는 0.01~0.22 m/s여야 합니다.")
    if not math.isfinite(timeout) or timeout < DT:
        raise ValueError("timeout은 0.1초 이상의 유한한 값이어야 합니다.")
    return int(math.floor(timeout / DT + 1e-9))

def drive(bot, left, right, duration):
    """좌우 바퀴의 실제 모터 명령을 duration초 유지하고 1초 감속. 반환 None."""
    if not all(math.isfinite(v) and abs(v) <= MAX_SPEED for v in (left, right)):
        raise ValueError("바퀴 속도 범위는 -0.22~0.22 m/s입니다.")
    if (not math.isfinite(duration) or duration < DT
            or not math.isclose(duration / DT, round(duration / DT), abs_tol=1e-8)):
        raise ValueError("duration은 양의 0.1초 배수여야 합니다.")
    try:
        bot.left_motor.set_speed(left)
        bot.right_motor.set_speed(right)
        bot.wait(duration)
    finally:
        bot.stop()
        bot.wait(1.0)

def forward(bot, distance, speed=0.12, timeout=25.0):
    """정지 상태에서 현재 정면으로 distance m 이동. odometry 이동량(m) 반환."""
    if not math.isfinite(distance) or distance < 0:
        raise ValueError("distance는 0 이상의 유한한 값이어야 합니다.")
    max_steps = _steps(speed, timeout)
    x0, y0, _ = bot.odometry
    try:
        for step in range(max_steps + 1):
            x, y, _ = bot.odometry
            travelled = math.hypot(x - x0, y - y0)
            remaining = distance - travelled
            if remaining <= DIST_TOL:
                return travelled
            if step == max_steps:
                raise TimeoutError("전진 목표에 시간 내 도달하지 못했습니다.")
            step_speed = min(speed, remaining / DT)
            bot.drive_wheels(step_speed, step_speed, duration=DT)
    finally:
        bot.stop()

def turn(bot, angle, speed=0.08, timeout=25.0):
    """정지 상태에서 상대 angle degree만큼 제자리 회전. 누적 회전량(deg) 반환."""
    if not math.isfinite(angle) or not -180 <= angle <= 180:
        raise ValueError("angle 범위는 -180~180 degree입니다.")
    max_steps = _steps(speed, timeout)
    _, _, previous = bot.odometry
    total = 0.0
    try:
        for step in range(max_steps + 1):
            _, _, current = bot.odometry
            total += angle_delta_deg(current, previous)
            previous = current
            remaining = angle - total
            if abs(remaining) <= ANGLE_TOL:
                return total
            if step == max_steps:
                raise TimeoutError("회전 목표에 시간 내 도달하지 못했습니다.")
            wheel_speed = min(speed, math.radians(abs(remaining)) * bot.wheel_separation / (2 * DT))
            direction = 1 if remaining > 0 else -1
            bot.drive_wheels(-direction * wheel_speed, direction * wheel_speed, duration=DT)
    finally:
        bot.stop()
