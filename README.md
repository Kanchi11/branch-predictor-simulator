# Branch Predictor Simulator (C)

A trace-driven simulator for three classic dynamic branch predictors. It replays a trace of
branch outcomes and reports the misprediction rate and the final predictor tables.

## Predictors
- **Bimodal**: table of 2-bit saturating counters indexed by PC bits
- **Gshare**: counters indexed by PC XOR an n-bit global branch history register
- **Hybrid**: bimodal + gshare with a chooser table of 2-bit counters that learns,
  per branch, which predictor to trust

## Build & run
```bash
make
gunzip -k traces/*.gz            # traces are stored compressed

./sim bimodal <M2> <tracefile>                 # M2 = PC bits used for indexing
./sim gshare  <M1> <N> <tracefile>             # N  = global history bits
./sim hybrid  <K> <M1> <N> <M2> <tracefile>    # K  = PC bits for the chooser table

cd traces && ../sim gshare 14 8 gcc_trace.txt
```
Trace format: `<hex PC> t|n` per line (taken / not taken).

## Example
```
./sim hybrid 5 10 7 5 jpeg_trace.txt
number of predictions:     2000000
number of mispredictions:  150343
misprediction rate:        7.52%
```

## Tests
`./run_tests.sh` checks 10 reference runs (bimodal, gshare and hybrid on gcc, jpeg and perl traces).
