"""Audit generated X27 results without rerunning Landscape or fitting parameters.

Uses the Python standard library. Optional portable output is a generated result
record, not a substitute for the archived manifest or fixed-location histories.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path


def require(condition, message):
    if not condition:
        raise ValueError(message)


def near(a, b, message):
    require(math.isclose(a, b, rel_tol=1e-10, abs_tol=1e-14), message)


def quantile(values, probability):
    index = probability * (len(values) - 1)
    lower = int(index)
    return values[lower] + (index - lower) * (values[min(lower + 1, len(values) - 1)] - values[lower])


def audit(directory, baseline=None):
    load = lambda name: json.loads((directory / name).read_text(encoding="utf-8"))
    result = load("moisture-screening-summary.json")
    exposure = load("moisture-summary.json")
    positions = load("moisture-positions.json")
    require(result["specification"] == load("moisture-screening-specification.json"), "archived specification differs")
    scenarios = {s["name"]: s for s in result["specification"]["scenarios"]}
    require(len(scenarios) == 30, "X27 expects 30 explicitly named records")
    periods = {p["period"]: p for p in result["periods"]}
    require(len(periods) == len(result["periods"]), "duplicate periods")
    monthly = [p for p in result["periods"] if p["period"] != "whole_run"]
    require(sum(p["days"] for p in monthly) == exposure["days"], "month day totals")
    require(periods["whole_run"]["days"] == exposure["days"], "whole-run days")
    for period in result["periods"]:
        require(period["last_global_date"] - period["first_global_date"] + 1 == period["days"], "period date coverage")
    for left, right in zip(monthly, monthly[1:]):
        require(left["last_global_date"] + 1 == right["first_global_date"], "monthly continuity")
    histories = {}
    with (directory / "moisture-screening-histories.jsonl").open(encoding="utf-8") as stream:
        for line in stream:
            row = json.loads(line)
            key = row["period"], row["scenario"]
            require(key not in histories and key[0] in periods and key[1] in scenarios, "unknown or duplicate history")
            require(row["days"] == periods[key[0]]["days"], "history period length")
            values = row["survival_by_position"]
            require(len(values) == len(positions), "position/history alignment")
            require(all(v is None or math.isfinite(v) and 0 <= v <= 1 for v in values), "survival range")
            histories[key] = values
    require(len(histories) == len(periods) * len(scenarios), "missing histories")
    soils = {str(p["anchor_soil"]) for p in positions}
    exposure_daily = [json.loads(line) for line in (directory / "moisture-daily.jsonl").read_text().splitlines()]
    checked = 0
    portable = []
    for period in result["periods"]:
        label = period["period"]
        days = [d for d in exposure_daily if label == "whole_run" or f'{d["year"]}-{d["month"]}' == label]
        require(len(days) == period["days"], "exposure/screening calendar mismatch")
        rows = {row["name"]: row for row in period["scenarios"]}
        require(set(rows) == set(scenarios), "scenario set mismatch")
        for name, row in rows.items():
            values = histories[label, name]
            require([v is None for v in values] == [v is None for v in histories[label, "control_zero"]], "scenario-dependent availability")
            require(set(row["by_anchor_soil"]) == soils, "soil strata mismatch")
            for soil, report in [(None, row["overall"]), *row["by_anchor_soil"].items()]:
                selected = [v for p, v in zip(positions, values) if soil is None or str(p["anchor_soil"]) == soil]
                valid = sorted(v for v in selected if v is not None)
                require(report["positions"] == len(selected) and report["complete_histories"] == len(valid), "history counts")
                require(report["excluded_incomplete_histories"] == len(selected) - len(valid), "exclusion counts")
                source = [d if soil is None else d["by_anchor_soil"][soil] for d in days]
                require(report["wet_limit_position_days"] == sum(d["wet_limit_count"] for d in source), "wet boundary counts")
                require(report["dry_limit_position_days"] == sum(d["dry_limit_count"] for d in source), "dry boundary counts")
                require(report["missing_position_days"] == sum(d["queries"] - d["status_counts"].get("available", 0) for d in source), "missing-day counts")
                require(report["zero_survival_histories"] == sum(v == 0 for v in valid), "zero survival counts")
                distribution = report["moisture_only_survival"]
                if valid:
                    near(report["mean_moisture_only_survival"], math.fsum(valid) / len(valid), "mean survival")
                    require(distribution["count"] == len(valid), "distribution count")
                    for key, probability in [("min", 0), ("p01", .01), ("p05", .05), ("median", .5), ("p95", .95), ("p99", .99), ("max", 1)]:
                        near(distribution[key], quantile(valid, probability), "survival quantile")
                else:
                    require(distribution is None and report["mean_moisture_only_survival"] is None, "empty stratum must be null")
            for i, value in enumerate(values):
                if value is None:
                    continue
                checked += 1
                if name == "control_zero":
                    require(value == 1, "zero control")
                if "_both_" in name and "prepupa" not in name:
                    near(value, histories[label, name.replace("_both_", "_wet_")][i] * histories[label, name.replace("_both_", "_dry_")][i], "wet/dry per-location factorisation")
                if "prepupa" in name:
                    reference = histories[label, "middle_both_0.01"][i]
                    near(value, reference ** (.5 if name.endswith("half") else .1), "prepupal hazard ratio")
                if label == "whole_run":
                    pieces = [histories[p["period"], name][i] for p in monthly]
                    require(all(v is not None for v in pieces), "annual availability")
                    near(value, math.prod(pieces), "whole-run/monthly product")
            portable.append({"period": label, "days": period["days"], "scenario": name,
                             "overall": row["overall"], "by_anchor_soil": row["by_anchor_soil"]})
        for i, control in enumerate(histories[label, "control_zero"]):
            for name in scenarios:
                if label == "whole_run":
                    require((histories[label, name][i] is None) == any(histories[p["period"], name][i] is None for p in monthly), "annual missing history rule")
            if control is None:
                continue
            for edge in ["wide", "middle", "narrow"]:
                for mode in ["wet", "dry", "both"]:
                    low, mid, high = [histories[label, f"{edge}_{mode}_{k}"][i] for k in ["0.001", "0.01", "0.05"]]
                    require(low + 1e-14 >= mid and mid + 1e-14 >= high, "strength monotonicity")
            for mode in ["wet", "dry", "both"]:
                for k in ["0.001", "0.01", "0.05"]:
                    wide, middle, narrow = [histories[label, f"{edge}_{mode}_{k}"][i] for edge in ["wide", "middle", "narrow"]]
                    require(wide + 1e-14 >= middle and middle + 1e-14 >= narrow, "nested interval monotonicity")
            near(histories[label, "middle_both_0.01_prepupa_tenth"][i], histories[label, "middle_both_0.001"][i], "duplicate tenth-strength identity")
    if baseline:
        prior = json.loads(baseline.read_text(encoding="utf-8"))
        current = dict(exposure)
        prior.pop("elapsed_seconds_after_hidden_year")
        current.pop("elapsed_seconds_after_hidden_year")
        require(prior == current, "exposure rerun differs from X25 baseline")
    hashes = {name: hashlib.sha256((directory / name).read_bytes()).hexdigest() for name in
              ["manifest.txt", "moisture-summary.json", "moisture-screening-summary.json", "moisture-screening-histories.jsonl", "moisture-screening-specification.json"]}
    print(f"PASS: {len(periods)} periods, {len(scenarios)} scenarios, {len(positions)} positions, {checked} complete-history endpoints audited")
    return {"schema": 1, "run": directory.name, "specification": result["specification"],
            "output_sha256": hashes, "verified_complete_history_endpoints": checked,
            "matches_x25_exposure_except_elapsed_time": bool(baseline), "results": portable}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run_directory", type=Path)
    parser.add_argument("--baseline-exposure", type=Path)
    parser.add_argument("--portable", type=Path)
    args = parser.parse_args()
    record = audit(args.run_directory, args.baseline_exposure)
    if args.portable:
        # A fresh generated record only: never overwrite an earlier result.
        with args.portable.open("x", encoding="utf-8") as stream:
            json.dump(record, stream, indent=2, allow_nan=False)
            stream.write("\n")
