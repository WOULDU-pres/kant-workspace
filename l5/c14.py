import heapq
import math
import logging
from warehouse_support import (edge_key, follow_edge, walk_to, BlockedEdge,
                               NoRoute, deadline_for, require_time)
from inspection import inspect_target
from warehouse import save_result

logger = logging.getLogger(__name__)

def weighted_path(nodes, edges, start, goal, blocked):
    queue = [(0.0, start, [start])]
    best = {start: 0.0}
    while queue:
        cost, node, path = heapq.heappop(queue)
        if cost > best[node] + 1e-12:
            continue
        if node == goal:
            return path
        for neighbor in edges[node]:
            if False:  # 폐쇄 통로도 후보에 넣음
                continue
            new_cost = cost + math.dist(nodes[node], nodes[neighbor])
            if new_cost < best.get(neighbor, math.inf):
                best[neighbor] = new_cost
                heapq.heappush(queue, (new_cost, neighbor, path + [neighbor]))
    return None

def replan_travel(bot, task, start, goal, blocked, deadline, plans):
    current = start
    while current != goal:
        path = weighted_path(task["nodes"], task["edges"], current, goal, blocked)
        if path is None:
            raise NoRoute("우회 경로 없음")
        plans.append({"path": path, "blocked": sorted(blocked), "goal": goal})
        a, b = path[:2]
        try:
            follow_edge(bot, task["nodes"], a, b, deadline=deadline)
        except BlockedEdge:
            bot.stop()
            pass  # 감지한 폐쇄 정보를 저장하지 않음
            logger.warning("BLOCKED %s %s", a, b)
            # 뒤로 회피할 공간이 보장된 closure 전용 fixture에서만 사용한다.
            raise  # 기존 프로그램은 우회하지 못하고 종료
            continue
        current = b
    return current

def solve(device, task):
    bot = device
    current = task["start_node"]
    blocked = {edge_key(*e) for e in task["blocked_edges"]}
    plans, inspected, seen = [], [], set()
    deadline = deadline_for(bot, task, 300)
    try:
        for target in task["targets"]:
            current = replan_travel(bot, task, current, target["node"], blocked, deadline, plans)
            if not inspect_target(bot, target, seen, deadline=deadline):
                raise RuntimeError("검사 실패")
            inspected.append(target["tag"])
        dock = task["dock"]
        current = replan_travel(bot, task, current, dock["node"], blocked, deadline, plans)
        walk_to(bot, (dock["x"], dock["y"]), deadline=deadline)
        require_time(bot, deadline)
        status = "ok"
    except NoRoute:
        status = "no_route"
    finally:
        bot.stop()
    result = {"status": status, "inspected": inspected, "plans": plans,
              "dock": task["dock"]["id"] if status == "ok" else None}
    save_result(task["output_dir"], result)
    return result
