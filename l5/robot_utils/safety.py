import math

def compute_stop_distance(speed: float, decel: float = 1.5) -> float:
    """일정 감속도 가정의 정지거리(m). speed는 속력(m/s)."""
    if not math.isfinite(speed) or not math.isfinite(decel) or speed < 0 or decel <= 0:
        raise ValueError("speed >= 0, decel > 0인 유한한 값이 필요합니다.")
    return speed ** 2 / (2 * decel)
