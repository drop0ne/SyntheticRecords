from pathlib import Path
import hashlib
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[1]
COMMANDS = [[ROOT / "build/synthetic-c"], [ROOT / "build/synthetic-cpp"],
            [sys.executable, ROOT / "python/synthetic_cli.py"]]


def run(cmd, args, code=0):
    p = subprocess.run(cmd + list(map(str, args)), capture_output=True, timeout=20)
    if p.returncode != code or bool(p.stderr) != bool(code) or (code and p.stdout):
        raise AssertionError((cmd, args, p.returncode, p.stderr[:120]))
    return p.stdout


if not __debug__:
    sys.exit("run without Python -O")
sys.path.insert(0, str(ROOT / "python"))
from synthetic import record
example = b"blue fox finds hill.\nblue wolf finds valley.\nblue wolf sees lake.\n"
assert record(42, 2) == "blue wolf sees lake."
for n in (-1, 2**32, True, 0.2):
    try:
        record(n, 2)
    except ValueError:
        continue
    raise AssertionError("invalid integer accepted")
last = (record(2**32-1, 2**32-1) + "\n").encode()
for lang, cmd in zip(("C", "C++", "Python"), COMMANDS):
    assert run(cmd, [0]) == b""
    assert run(cmd, [3, 42]) == example
    assert run(cmd, [1, 2**32-1, 2**32-1]) == last
    for args in [[], [-1], ["00"], [1000001], [1, -1], [1, 2**32],
                 [2, 0, 2**32-1], [1, 1, 2**32], [1, 2, 3, 4]]:
        run(cmd, args, 2)
    start = time.perf_counter()
    whole = run(cmd, [40000, 7])
    elapsed = time.perf_counter() - start
    assert hashlib.sha256(whole).hexdigest() == "4c900589bd82cad6b347589349eafe177b11cc64ff4d1e019dfffb62e567ba29"
    assert whole == run(cmd, [12001, 7]) + run(cmd, [27999, 7, 12001])
    assert len(whole.splitlines()) == 40000
    print(lang, "40000 rows, seconds", round(elapsed, 5))
