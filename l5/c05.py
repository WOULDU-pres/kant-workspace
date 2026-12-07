from copy import deepcopy

def append_record(record, log=[]):
    log.append(record)
    return log

def clone_log(log):
    return log.copy()

def solve(device, task):
    records = task["records"]
    a = append_record(records[0])
    b = append_record(records[1])
    c = append_record(records[2])
    before = deepcopy([a, b, c])
    records[0]["samples"][0] += 1000
    after_input = deepcopy(a)
    cloned = clone_log(a)
    cloned[0]["samples"][0] += 10
    explicit = []
    reused = append_record(records[1], explicit)
    append_record(records[2], explicit)
    return {"before": before, "after_input": after_input,
            "after_clone": a, "clone": cloned,
            "explicit": explicit, "same": reused is explicit}
