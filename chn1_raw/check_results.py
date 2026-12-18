"""Сверка двух стендовых прогонов без запуска сетевого обмена."""
import csv
import re
from collections import Counter
from pathlib import Path

RESULTS = Path(__file__).resolve().parents[1] / "results"
SAMPLE = re.compile(r"sample cycle=(\d+) duration_ns=(\d+) partials_seen=(\d+) valid=([01])")


def check(seconds):
    def read(name):
        return (RESULTS / f"{seconds}s_{name}").read_text(encoding="utf-8").strip()

    def require(ok, message):
        if not ok:
            raise SystemExit(f"{seconds} s: {message}")

    summary = read("chain_summary.txt")
    values = dict(line.split("=", 1) for line in summary.splitlines()[1:])
    log = read("node1.log")
    require(log.endswith(summary), "summary differs from node1.log")
    require(read("node1.rc") == "0" and "all 2 responders READY" in log, "run failed")
    require(int(values["duration_s"]) == seconds and values["node_count"] == "3", "run settings")
    completed = int(values["cycles_completed"])
    started = int(values["cycles_started"])
    require(started == completed + int(values["timeouts"]), "cycle counts differ")
    first = int(values["first_over_200us_cycle"])
    over = int(values["over_200us_count"])
    require((over > 0) == (int(values["max_ns"]) > 200000) == (first > 0), "threshold mismatch")
    rows = csv.DictReader(read("chain_samples.csv").splitlines())
    logged = iter(SAMPLE.finditer(log))
    counts = Counter()
    seen = set()
    for row in rows:
        sample = tuple(int(row[k]) for k in ("cycle_id", "duration_ns", "partials_seen", "result_valid"))
        i, ns, _, valid = sample
        match = next(logged, None)
        require(match and tuple(map(int, match.groups())) == sample, f"log mismatch at {i}")
        require(0 < i <= started and i not in seen and valid == 1, f"invalid sample {i}")
        require(int(values["min_ns"]) <= ns <= int(values["max_ns"]), f"range at {i}")
        require(round(float(row["duration_us"]) * 1000) == ns, f"units at {i}")
        require(int(row["over_200us"]) == (ns > 200000), f"threshold flag at {i}")
        if i == first:
            require(ns == int(values["first_over_200us_ns"]) and ns > 200000, "first exceedance")
        counts[ns] += 1
        seen.add(i)
    expected = {1, *range(50, started + 1, 50)}
    if first:
        expected.add(first)
    require(seen == expected and next(logged, None) is None, "sample IDs differ")
    for kind in ("all", "node01"):
        lower = total = 0
        for row in csv.DictReader(read(f"timing_hist_{kind}.csv").splitlines()):
            start, end, n = map(int, (row["bin_start_ns"], row["bin_end_ns"], row["count"]))
            require(start == lower and start < end, "histogram boundaries")
            require(n == sum(v for k, v in counts.items() if start <= k < end), "histogram count")
            total += n
            lower = end
        require(total == len(seen), "histogram total")
    print(f"{seconds}s: files OK, completed={completed}, timeouts={values['timeouts']}, "
          f"invalid={values['invalid_results']}, samples={len(seen)}, over_200us={over}, "
          f"latency={'FAIL' if over else 'PASS'}")


if __name__ == "__main__":
    for duration in (60, 600):
        check(duration)
