#!/usr/bin/env python3
"""Interleaved A/B benchmark runner for ZenitUI.

Runs `base` and `head` binaries back-to-back in alternating order on the same
machine to cancel out shared-runner / noisy-neighbor variance.
"""

from __future__ import annotations

import argparse
import json
import os
import shlex
import shutil
import statistics
import subprocess
import sys
import tempfile
from pathlib import Path


def format_us(us: float) -> str:
    if us >= 10_000.0:
        return f"{us / 1000.0:.2f} ms"
    if us >= 100.0:
        return f"{us:.1f} us"
    if us >= 1.0:
        return f"{us:.2f} us"
    return f"{us:.4f} us"


def run_once(
    binary: str,
    repeats: int,
    cwd: str,
    wrapper: list[str],
    pin_core: int | None,
) -> dict[str, float]:
    fd, tmp_path = tempfile.mkstemp(prefix="zenit_bench_", suffix=".json")
    os.close(fd)
    try:
        os.unlink(tmp_path)
    except OSError:
        pass

    cmd: list[str] = []
    if wrapper:
        cmd.extend(wrapper)
    if pin_core is not None and shutil.which("taskset"):
        cmd.extend(["taskset", "-c", str(pin_core)])
    cmd.extend([os.path.abspath(binary), "--json", "--repeats", str(repeats), "--out", tmp_path])

    try:
        proc = subprocess.run(
            cmd,
            cwd=cwd,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            check=False,
        )
        if proc.returncode != 0:
            sys.stderr.write(f"[bench_ab] Command failed ({proc.returncode}): {' '.join(cmd)}\n")
            if proc.stderr:
                sys.stderr.write(proc.stderr + "\n")
            if proc.stdout:
                sys.stderr.write(proc.stdout + "\n")
            sys.exit(proc.returncode)

        if os.path.exists(tmp_path) and os.path.getsize(tmp_path) > 0:
            raw = Path(tmp_path).read_text(encoding="utf-8")
        else:
            # Backwards-compatibility fallback if base binary doesn't support --out yet.
            idx = proc.stdout.find("[")
            raw = proc.stdout[idx:] if idx >= 0 else proc.stdout

        entries = json.loads(raw)
        return {str(e["name"]): float(e["value"]) for e in entries}
    finally:
        if os.path.exists(tmp_path):
            try:
                os.unlink(tmp_path)
            except OSError:
                pass


def main() -> int:
    ap = argparse.ArgumentParser(description="ZenitUI interleaved A/B benchmark comparison")
    ap.add_argument("--title", default="Benchmarks", help="Section heading for Markdown output")
    ap.add_argument("--base", required=True, help="Path to base benchmark binary")
    ap.add_argument("--head", required=True, help="Path to head (PR) benchmark binary")
    ap.add_argument("--base-cwd", default=".", help="Working directory for base binary")
    ap.add_argument("--head-cwd", default=".", help="Working directory for head binary")
    ap.add_argument("--rounds", type=int, default=7, help="Number of interleaved A/B rounds")
    ap.add_argument("--repeats", type=int, default=1, help="--repeats passed to binary per round")
    ap.add_argument("--threshold", type=float, default=12.0, help="Delta %% threshold for reg/imp")
    ap.add_argument("--wrapper", default="", help="Optional wrapper command (e.g. xvfb-run ...)")
    ap.add_argument("--pin-core", type=int, default=None, help="Pin binary to CPU core via taskset")
    ap.add_argument("--md-out", default="", help="Write Markdown report to this file")
    ap.add_argument("--fail-on-regression", action="store_true", help="Exit 2 if regressions found")
    args = ap.parse_args()

    wrapper = shlex.split(args.wrapper) if args.wrapper else []
    rounds = max(1, args.rounds)
    min_agree = max(1, rounds - 1) if rounds >= 3 else rounds

    base_samples: dict[str, list[float]] = {}
    head_samples: dict[str, list[float]] = {}
    order: list[str] = []

    def record(dst: dict[str, list[float]], data: dict[str, float]) -> None:
        for k, v in data.items():
            if k not in order:
                order.append(k)
            dst.setdefault(k, []).append(v)

    for r in range(rounds):
        first = "base" if (r % 2 == 0) else "head"
        sys.stderr.write(f"[bench_ab] {args.title}: round {r + 1}/{rounds} ({first} first)\n")
        if r % 2 == 0:
            record(base_samples, run_once(args.base, args.repeats, args.base_cwd, wrapper, args.pin_core))
            record(head_samples, run_once(args.head, args.repeats, args.head_cwd, wrapper, args.pin_core))
        else:
            record(head_samples, run_once(args.head, args.repeats, args.head_cwd, wrapper, args.pin_core))
            record(base_samples, run_once(args.base, args.repeats, args.base_cwd, wrapper, args.pin_core))

    regressions = 0
    improvements = 0
    rows: list[str] = []

    for name in order:
        b_vals = base_samples.get(name, [])
        h_vals = head_samples.get(name, [])

        if not b_vals and h_vals:
            h_med = statistics.median(h_vals)
            rows.append(f"| `{name}` | — | {format_us(h_med)} | NEW | 🆕 |")
            continue
        if b_vals and not h_vals:
            b_med = statistics.median(b_vals)
            rows.append(f"| `{name}` | {format_us(b_med)} | — | REMOVED | 🗑️ |")
            continue

        b_med = statistics.median(b_vals)
        h_med = statistics.median(h_vals)
        paired_ratios = [h / b for b, h in zip(b_vals, h_vals) if b > 0.0]
        med_ratio = statistics.median(paired_ratios) if paired_ratios else 1.0
        delta_pct = (med_ratio - 1.0) * 100.0

        slower = sum(1 for x in paired_ratios if x > 1.0)
        faster = sum(1 for x in paired_ratios if x < 1.0)

        if delta_pct >= args.threshold and slower >= min_agree:
            status = f"🔴 REG ({slower}/{len(paired_ratios)})"
            regressions += 1
        elif delta_pct <= -args.threshold and faster >= min_agree:
            status = f"🟢 IMP ({faster}/{len(paired_ratios)})"
            improvements += 1
        else:
            status = "⚪ ok"

        rows.append(
            f"| `{name}` | {format_us(b_med)} | {format_us(h_med)} | {delta_pct:+.1f}% | {status} |"
        )

    header_icon = "⚠️" if regressions > 0 else "✅"
    lines = [
        f"### {header_icon} {args.title}",
        "",
        f"Interleaved A/B (**{rounds} rounds**, paired median, threshold **±{args.threshold:.0f}%**, "
        f"consensus **{min_agree}/{rounds}**): "
        f"**{regressions}** regression(s), **{improvements}** improvement(s).",
        "",
        "| Benchmark | Base | PR | Paired Δ | Status |",
        "| :--- | ---: | ---: | ---: | :--- |",
        *rows,
        "",
    ]
    md = "\n".join(lines)

    if args.md_out:
        Path(args.md_out).write_text(md, encoding="utf-8")
    else:
        print(md)

    if args.fail_on_regression and regressions > 0:
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())