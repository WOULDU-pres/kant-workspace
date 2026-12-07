def angle_delta_deg(current, previous):
    """두 heading의 차이를 [-180, 180) degree로 반환한다."""
    return (current - previous + 180) % 360 - 180
