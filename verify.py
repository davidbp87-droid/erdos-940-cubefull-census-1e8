#!/usr/bin/env python3
"""Independent stdlib verifier for the Erdős #940 (r=3) census package.

Checks, without trusting the C search code:
 1. data/cube_full_list.txt is exactly the set of positive cube-full
    integers <= 10^8, regenerated here by an independent recursion over
    prime exponents >= 3; each listed value is also factor-checked.
 2. counts.csv cube-full counts match the list at every threshold.
 3. Full independent recomputation of representable counts up to 10^6
    (Python big-int bitmask shifts) compared with counts.csv at 10^5, 10^6,
    including the longest non-representable run.
Completeness up to 10^8 rests on the two C programs (bitset shifts and
direct triple enumeration), whose logs and FNV hashes agree.
"""
import csv, sys
from pathlib import Path

root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path('.')
def fail(msg):
    print('FAIL:', msg); sys.exit(1)

def primes_upto(n):
    s = bytearray(b'\x01')*(n+1); s[0:2] = b'\x00\x00'
    for i in range(2, int(n**0.5)+1):
        if s[i]: s[i*i::i] = b'\x00'*len(s[i*i::i])
    return [i for i, v in enumerate(s) if v]

N = 10**8
ps = primes_upto(464)
vals = []
def rec(start, prod):
    vals.append(prod)
    for i in range(start, len(ps)):
        p = ps[i]; v = prod * p**3
        if v > N: break
        while v <= N:
            rec(i+1, v)
            if v > N//p: break
            v *= p
rec(0, 1)
vals.sort()
listed = [int(x) for x in open(root/'data/cube_full_list.txt')]
if listed != vals:
    fail(f'cube-full list mismatch: listed {len(listed)} regenerated {len(vals)}')
# factor-check each listed value is cube-full
small = primes_upto(1000)
for n in listed:
    m = n
    for p in small:
        if p*p > m: break
        if m % p == 0:
            e = 0
            while m % p == 0: m //= p; e += 1
            if e < 3: fail(f'{n} not cube-full (prime {p} exponent {e})')
    if m > 1 and n != 1:
        # remaining factor is prime or product of two primes > 1000 or a prime power;
        # exponent of any prime in it must be >=3, so m must be a perfect cube/power:
        # check m is not prime and not product of distinct large primes by cube-root test
        r = round(m ** (1/3))
        ok = any(r0**3 == m for r0 in (r-1, r, r+1)) or \
             any(r0**4 == m for r0 in range(max(2,int(m**0.25)-1), int(m**0.25)+2)) or \
             any(r0**5 == m for r0 in range(max(2,int(m**0.2)-1), int(m**0.2)+2))
        if not ok:
            # could still be p^3*q^3 etc. with p,q>1000 impossible since (1009*1013)^3 > 1e8;
            # or p^6, p^7... covered by perfect-power checks below
            ok = any(round(m**(1/e))**e == m for e in range(6, 27))
        if not ok: fail(f'{n} residual {m} not a prime power with exponent>=3')
print(f'cube_full_list.txt: {len(listed)} values, exact set regenerated + factor-checked')

rows = list(csv.DictReader(open(root/'data/counts.csv')))
for r in rows:
    for k in ('threshold','cube_full_count','representable','nonrepresentable',
              'longest_nonrep_run','run_start','run_end'):
        r[k] = int(r[k])
    if sum(1 for v in listed if v <= r['threshold']) != r['cube_full_count']:
        fail(f"cube-full count at {r['threshold']}")
    if r['representable'] + r['nonrepresentable'] != r['threshold']:
        fail('rep+nonrep != threshold')
    if r['run_end'] - r['run_start'] + 1 != r['longest_nonrep_run']:
        fail('run length identity')
print('counts.csv cube-full counts + identities: OK')

# independent recomputation up to 1e6 with big-int bitmasks (bit n = integer n)
M = 10**6
F = [v for v in vals if v <= M]
pair = 0
for i, f in enumerate(F):
    for g in F[i:]:
        if f+g > M: break
        pair |= 1 << (f+g)
res = pair
for f in F:
    res |= f and (pair << f)
    res |= 1 << f
res &= (1 << (M+1)) - 2  # drop bit 0 and bits > M
for r in rows:
    T = r['threshold']
    if T > M: break
    mask = res & ((1 << (T+1)) - 2)
    rep = bin(mask).count('1')
    if rep != r['representable']:
        fail(f'python recomputation at {T}: {rep} != {r["representable"]}')
    # longest non-representable run in [1,T]
    best = run = 0; best_start = cur = 1
    raw = mask.to_bytes((T+8)//8, 'little')
    for n in range(1, T+1):
        bit = (raw[n//8] >> (n % 8)) & 1
        if not bit:
            if run == 0: cur = n
            run += 1
            if run > best: best, best_start = run, cur
        else:
            run = 0
    if (best, best_start, best_start+best-1) != (r['longest_nonrep_run'], r['run_start'], r['run_end']):
        fail(f'longest run at {T}: {(best,best_start)} != {(r["longest_nonrep_run"],r["run_start"])}')
print('pure-Python recomputation up to 1e6 (counts + longest run): OK')
print('PASS')
