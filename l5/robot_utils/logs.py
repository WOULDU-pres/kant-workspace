# TODO 1: 셀 19에서 pins의 기본값을 찾아 아래 줄의 log 옆에 있는 [] 자리에 쓴다.
def add_reading(value, log=[]):
    if log is None:
        log = []
    log.append(value)
    return log
