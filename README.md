# SyntheticRecords 0.1.0

**Copyright © 2026 Jacob Dougherty. All rights reserved.**

This code is public for researchers and testers. For licensing and permissions,
contact [drop0ne@outlook.com](mailto:drop0ne@outlook.com). I’m open to fair,
good-faith proposals. [Read the full notice](LICENSE).

Generate reproducible offline text fixtures for ingestion, deduplication and
tokenizer tests. Each row consists of a color, an animal, a verb, a place and
a period. The grammar is deliberately small. Expect repeats. No user data
or third-party corpus is included.

## Use

Run Make in this folder with C11 and C++17 compilers, or run the Python
3.9+ CLI alone. There are no third-party dependencies.

~~~sh
make
./build/synthetic-c 3 42
./build/synthetic-cpp 3 42
python3 python/synthetic_cli.py 3 42
make test
~~~

Each command with seed 42 prints the same three lines.

~~~text
blue fox finds hill.
blue wolf finds valley.
blue wolf sees lake.
~~~

Pass COUNT, optionally SEED, then optionally START. Use decimal integers
without leading zeroes. Count is 0 through 1,000,000 per call. The default
seed and starting index are zero. The seed and every requested index must
fit in unsigned 32 bits. Each emitted row is ASCII plus LF. Exit status is
0 on success, 1 for output or allocation failure, and 2 for bad arguments.
Check status before accepting output. Use START to concatenate or regenerate
a specific range without stepping through previous records.

## Copy one library

- C uses c/synthetic.h. Pass seed, index, a char array of SYNTHETIC_CAP
  bytes and its capacity to synthetic_record. It returns the payload length
  excluding the terminating NUL, or zero for an invalid output buffer.
- C++ uses cpp/synthetic.hpp. Call synthetic::record(seed, index) for a
  std::string. Handle allocation errors.
- Python uses python/synthetic.py. Call record(seed, index) for a string.
  Bad arguments raise ValueError. Native arguments are uint32_t.

Libraries return one line without its LF. Terms are listed in each module.
Start with seed + 2654435761 times index. For each of four columns replace
the state with 1664525 times state plus 1013904223. Use the upper three
bits to select the term. All arithmetic wraps to 32 bits. The method
is a deterministic fixture generator with only 4096 possible sentences.
It provides no entropy or guarantees about statistical independence.

## Verify

0.1.0 · December 30, 2026 · Initial version. Make test checks a
fixed example, bad ranges, index overflow, concatenated shards, and a
40,000-row SHA-256 fixture in all three languages. It reports wall time
including process launch and capture. For native sanitizer checks, run
make clean followed by the command below with a compatible GCC toolchain.

~~~sh
ASAN_OPTIONS=detect_leaks=0:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 \
make test FLAGS='-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie'
~~~
