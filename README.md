# Thirteen-letter lookahead bounds for random common subsequences

See [the exact results](RESULTS.md) and [proof](PROOF.md). All values are unrefereed. The main four-letter constant and the binary result are outside this certificate. The twelve-letter comparison for alphabets 31 to 33 uses the earlier exact rates, including their original local-law files. Every needed law file is included here.

## Offline verification

Use Linux with Python 3.11+, g++ with C++17 and OpenMP, 4 GiB available RAM and 1 GiB free disk. Run inside a writable copy. Each requested alphabet is processed in sequence. No network, solver, third-party Python module or downloaded witness is needed.

~~~sh
set -eu
sha256sum --quiet -c SHA256SUMS.txt
OMP_NUM_THREADS=8 python3 -BISOWerror verify.py > actual.log
diff -u replay.log actual.log
~~~

The driver reconstructs a complete file of actions and potentials, compares all step logs and the file digest, and passes it to a different checker. It then verifies the exact arithmetic and the comparison to Xu’s equation (8). Require exit code zero. Run a subset by naming integers after verify.py. The tamper tests are attached to 31. The --summary flag checks arithmetic only.

## Files

The cases.json file pins lambda numerators, source families, rates, witness hashes and comparison floors. The denominator of lambda is 32 and the rate denominator is 10^14. Each q*.law gives a complete list of permitted blocks and the integer masses for their local test. An omitted block is unavailable. The potential files are ephemeral. The build and verification logs and controls.log record exact expected output. See SOURCES.md for the mathematical reference and provenance.

For an additional independent calculation of the comparison column, run `python3 -BISOWerror comparison.py` and compare the output with comparison.log. This uses exact fractions, first skipping cells where the crude bound on each subtracted term already suffices. It checks every remaining cell directly.
