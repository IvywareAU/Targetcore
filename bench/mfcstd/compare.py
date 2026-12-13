#!/usr/bin/env python3
# Copyright © 2026 Khrustal & Mann
#              MELBOURNE, VICTORIA, AUSTRALIA, 3000
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
# implied. See the License for the specific language governing
# permissions and limitations under the License.
"""
compare.py -- Phase 4 of MFC_COLLECTIONS_PLAN.md: pair the old and new runs.

    compare.py RESULTS_DIR [--md results.md] [--csv results.csv]

RESULTS_DIR holds old/ and new/, each with one log per (bench, run), written by
run_windows.ps1 or run_linux.sh. Every PERFJSON line (perf_common.h) is one
sample of one case; a case is (bench, case, param, unit).

Per case and side, over the runs: the median of the per-run p50, the spread of
the per-run p50 (min..max), the median of the per-run p99, and the median CPU
per op where the bench reported one. Delta is new against old on the median
p50, signed so that NEGATIVE IS BETTER for times and POSITIVE IS BETTER for
rates (unit ending in "/s"). "within spread" means the two sides' min..max
ranges overlap: the run did not separate them.

Nothing here decides anything. The decision is the project owner's.
"""
import argparse
import csv
import json
import os
import re
import statistics
import sys
from collections import defaultdict

PERFJSON = re.compile(r'^PERFJSON (\{.*\})\s*$')
PERFBOX = re.compile(r'^PERFBOX (\{.*\})\s*$')


def load(side_dir):
    """{case_key: [sample dict per run]}, plus the PERFBOX lines seen."""
    cases = defaultdict(list)
    boxes = {}
    failures = []
    for name in sorted(os.listdir(side_dir)):
        if not name.endswith('.log'):
            continue
        path = os.path.join(side_dir, name)
        with open(path, encoding='utf-8', errors='replace') as f:
            text = f.read()
        if 'RESULT FAIL' in text or 'THROWN' in text or 'CHECK FAILED' in text:
            failures.append(name)
        for line in text.splitlines():
            m = PERFJSON.match(line)
            if m:
                d = json.loads(m.group(1))
                key = (d['bench'], d['case'], d['param'], d['unit'])
                cases[key].append(d)
                continue
            m = PERFBOX.match(line)
            if m:
                d = json.loads(m.group(1))
                boxes[d.get('bench', '?')] = d
    return cases, boxes, failures


def summarise(samples):
    p50 = [s['p50'] for s in samples]
    p99 = [s['p99'] for s in samples]
    cpu = [s['cpu_per_op'] for s in samples if s.get('cpu_per_op') is not None]
    return {
        'runs': len(samples),
        'p50': statistics.median(p50),
        'lo': min(p50),
        'hi': max(p50),
        'p99': statistics.median(p99),
        'cpu': statistics.median(cpu) if cpu else None,
    }


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('results')
    ap.add_argument('--md', default=None)
    ap.add_argument('--csv', default=None)
    a = ap.parse_args()

    old, old_box, old_fail = load(os.path.join(a.results, 'old'))
    new, new_box, new_fail = load(os.path.join(a.results, 'new'))
    keys = sorted(set(old) | set(new))

    rows = []
    for k in keys:
        bench, case, param, unit = k
        o = summarise(old[k]) if k in old else None
        n = summarise(new[k]) if k in new else None
        delta = verdict = ''
        if o and n and o['p50']:
            d = (n['p50'] - o['p50']) / o['p50'] * 100.0
            delta = '%+.1f%%' % d
            rate = unit.endswith('/s')
            better = d > 0 if rate else d < 0
            overlap = not (n['hi'] < o['lo'] or n['lo'] > o['hi'])
            verdict = 'within spread' if overlap else ('new faster' if better else 'new SLOWER')
        rows.append((bench, case, param, unit, o, n, delta, verdict))

    def cell(s, key):
        if not s or s[key] is None:
            return ''
        return '%.1f' % s[key]

    def spread(s):
        return '' if not s else '%.1f..%.1f' % (s['lo'], s['hi'])

    out = []
    meta_path = os.path.join(a.results, 'sides.json')
    if os.path.exists(meta_path):
        with open(meta_path, encoding='utf-8') as f:
            meta = json.load(f)
        out.append('Sides: ' + json.dumps(meta))
        out.append('')
    for side, box in (('old', old_box), ('new', new_box)):
        for b, d in sorted(box.items()):
            out.append('- %s %s: host=%s os=%s cores=%s compiler=%s config=%s' %
                       (side, b, d.get('host'), d.get('os'), d.get('cores'),
                        d.get('compiler'), d.get('config')))
    if old_fail or new_fail:
        out.append('')
        out.append('**Runs that reported a failure (their numbers are not results):** '
                   'old %s, new %s' % (old_fail or '-', new_fail or '-'))
    out.append('')
    out.append('| bench | case | param | unit | runs | old p50 | old spread | new p50 | new spread '
               '| delta | verdict | old p99 | new p99 | old cpu | new cpu |')
    out.append('|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|')
    for bench, case, param, unit, o, n, delta, verdict in rows:
        runs = '%s/%s' % (o['runs'] if o else 0, n['runs'] if n else 0)
        out.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |' % (
            bench, case, param, unit, runs, cell(o, 'p50'), spread(o), cell(n, 'p50'), spread(n),
            delta, verdict, cell(o, 'p99'), cell(n, 'p99'), cell(o, 'cpu'), cell(n, 'cpu')))
    text = '\n'.join(out) + '\n'
    sys.stdout.write(text)
    if a.md:
        with open(a.md, 'w', encoding='utf-8') as f:
            f.write(text)
    if a.csv:
        with open(a.csv, 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f)
            w.writerow(['bench', 'case', 'param', 'unit', 'old_runs', 'old_p50', 'old_lo', 'old_hi',
                        'old_p99', 'old_cpu', 'new_runs', 'new_p50', 'new_lo', 'new_hi', 'new_p99',
                        'new_cpu', 'delta', 'verdict'])
            for bench, case, param, unit, o, n, delta, verdict in rows:
                def g(s, k):
                    return '' if not s or s.get(k) is None else s[k]
                w.writerow([bench, case, param, unit,
                            g(o, 'runs'), g(o, 'p50'), g(o, 'lo'), g(o, 'hi'), g(o, 'p99'), g(o, 'cpu'),
                            g(n, 'runs'), g(n, 'p50'), g(n, 'lo'), g(n, 'hi'), g(n, 'p99'), g(n, 'cpu'),
                            delta, verdict])
    return 1 if (old_fail or new_fail) else 0


if __name__ == '__main__':
    sys.exit(main())
