> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Apparent Solar Clock from C to C++20

Both versions passed the display comparison. The rewrite resolved 230 targeted timer discrepancies. The timer compares numeric fields and handles the year boundary explicitly. The module no longer imports libm or libc. See the [forensic review](FORENSIC-AUDIT.md).

## Time per call

Median nanoseconds through the same Common public loader. The ratio is the old median divided by the new median.

| Profile | Operation | 1.0.12 C | 1.0.13 C++20 | Ratio |
| --- | --- | ---: | ---: | ---: |
| Portable | Format · hours and minutes | 412.16 | 146.23 | 2.82× |
| Portable | Format · with seconds | 457.51 | 150.42 | 3.04× |
| Portable | Next tick · hours and minutes | 7,926.97 | 346.91 | 22.85× |
| Portable | Next tick · with seconds | 6,874.64 | 189.00 | 36.37× |
| Aggressive | Format · hours and minutes | 471.91 | 153.84 | 3.07× |
| Aggressive | Format · with seconds | 515.32 | 152.18 | 3.39× |
| Aggressive | Next tick · hours and minutes | 7,163.34 | 346.02 | 20.70× |
| Aggressive | Next tick · with seconds | 6,353.07 | 231.33 | 27.46× |

## Installed size

The figures count the regular files in each local Debian package in bytes, excluding dpkg metadata and filesystem allocation.

| Profile | Files | 1.0.12 C | 1.0.13 C++20 | Change |
| --- | --- | ---: | ---: | ---: |
| Portable | Module | 14,304 | 13,504 | 5.6% smaller |
| Portable | Module + PDF | 19,186 | 18,544 | 3.3% smaller |
| Aggressive | Module | 18,400 | 13,504 | 26.6% smaller |
| Aggressive | Module + PDF | 23,282 | 18,544 | 20.4% smaller |

## Reproduce

Build [1.0.12](https://github.com/Infiltrator-Projects/Clock-Solar/tree/71d414af69ca32457f36dfa4aca2673f961c0927) and this release on the same host. Use `make deb` for portable packages or `make native-deb` for aggressive CPU-specific packages. Extract both packages with `dpkg-deb -x` to separate directories. In the new checkout run the following, adjusting the paths and CPU to suit the host.

```sh
make build/benchmark
taskset -c 2 build/benchmark \
  "old/System/Resources/Clocks/Apparent Solar Clock.so" \
  "new/System/Resources/Clocks/Apparent Solar Clock.so"
```

Both modules were rebuilt from their respective source trees using the same compiler on Debian 13 x86-64, GCC 14.2, virtualised Xeon Platinum 8573C. The installed files were extracted after stripping. For each operation the [harness](../tests/benchmark.cpp) warms up with 10,000 calls and alternates the running order over nine pairs of 30,000 calls. It checks batch totals, uses the same timestamps, longitude 145.4° east and locale `en_AU`, and alternates horizontal and vertical layout. Separate [correctness tests](VALIDATION.md) compare individual readings and delays.

Timing varies with CPU and system load. This measures callback execution only. The [results file](../VALIDATION-RESULTS.json) retains the minima, maxima and module hashes.
