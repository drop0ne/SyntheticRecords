import re
import sys
from synthetic import record


def main(args):
    if not 1 <= len(args) <= 3 or not all(re.fullmatch(r"0|[1-9][0-9]{0,9}", s) for s in args):
        raise ValueError("usage: synthetic COUNT [SEED [START]]")
    count, seed, start = list(map(int, args)) + [0] * (3 - len(args))
    if count > 1_000_000 or max(seed, start) >= 2**32 or start + count > 2**32:
        raise ValueError("count, seed or index out of range")
    for i in range(start, start + count):
        sys.stdout.buffer.write(record(seed, i).encode("ascii") + b"\n")
    sys.stdout.buffer.flush()


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except ValueError as exc:
        print(exc, file=sys.stderr)
        sys.exit(2)
    except (OSError, MemoryError) as exc:
        print("I/O or allocation failure", exc, file=sys.stderr)
        try:
            sys.stdout.buffer.close()
        except OSError:
            pass
        sys.exit(1)
