#!/usr/bin/env python3
"""Negative controls: mutated data must FAIL verify.py; unmutated must PASS."""
import shutil, subprocess, sys, tempfile
from pathlib import Path
HERE = Path(__file__).resolve().parent

def mut_count(root):
    p = root/'data/counts.csv'; lines = p.read_text().splitlines()
    f = lines[2].split(','); f[2] = str(int(f[2])+1); f[3] = str(int(f[3])-1)
    lines[2] = ','.join(f); p.write_text('\n'.join(lines)+'\n')
def mut_list(root):
    p = root/'data/cube_full_list.txt'; lines = p.read_text().splitlines()
    del lines[50]; p.write_text('\n'.join(lines)+'\n')
def mut_run(root):
    p = root/'data/counts.csv'; lines = p.read_text().splitlines()
    f = lines[1].split(','); f[5] = str(int(f[5])+1); f[7] = str(int(f[7])+1)
    lines[1] = ','.join(f); p.write_text('\n'.join(lines)+'\n')
MUTATIONS = [('representable count incremented', mut_count),
             ('cube-full entry deleted', mut_list), ('longest run altered', mut_run)]

def run_case(name, mutate):
    with tempfile.TemporaryDirectory() as td:
        root = Path(td)
        shutil.copytree(HERE/'data', root/'data')
        if mutate: mutate(root)
        r = subprocess.run([sys.executable, str(HERE/'verify.py'), str(root)],
                           capture_output=True, text=True)
        ok = (r.returncode == 0) if mutate is None else (r.returncode != 0)
        print(f"{name}: verify exit={r.returncode} -> {'OK' if ok else 'UNEXPECTED'}")
        if not ok:
            print(r.stdout[-2000:], r.stderr[-2000:]); sys.exit(1)

for name, fn in MUTATIONS:
    run_case(name, fn)
run_case('unmutated', None)
print('NEGATIVE CONTROLS PASS')
