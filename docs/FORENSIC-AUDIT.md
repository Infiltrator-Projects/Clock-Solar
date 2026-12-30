> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of Apparent Solar Clock 1.0.12

The [original README](https://github.com/Infiltrator-Projects/Clock-Solar/blob/71d414af69ca32457f36dfa4aca2673f961c0927/README.md), [C source](https://github.com/Infiltrator-Projects/Clock-Solar/blob/71d414af69ca32457f36dfa4aca2673f961c0927/src/provider.c), [prior audit](https://github.com/Infiltrator-Projects/Clock-Solar/blob/71d414af69ca32457f36dfa4aca2673f961c0927/FORENSIC-AUDIT.json) and published portable package establish the baseline. The release keeps the interface, the installed file names and the original regression data.

## Behaviour

The original formatter passed the sampled comparisons, including the leap-year correction already present in 1.0.12. Two scheduling errors were reproducible in the released package.

| Independent check | 1.0.12 failures | 1.0.13 failures |
| --- | ---: | ---: |
| Year boundaries, 800 targeted cases | 227 | 0 |
| Last representable timestamps, 10 cases | 3 | 0 |

At `2023-12-31T23:59:59.999Z`, longitude `0.6698938370447249° E` and seconds hidden, the first change is **1 ms** away. The C clock returned **60,039 ms**. Its binary search assumed that once the text changed it stayed different for the rest of the search. At the switch between years with 365 and 366 days this assumption fails. The C++ timer splits the search at midnight on 1 January. It measures the old and new readings numerically, avoiding repeated text formatting.

The former timer also rejected a request if its fixed look-ahead extended beyond the signed timestamp limit. A valid change could still fall inside the reachable part. The new timer clips its search to that part and writes the delay only on success. See the [derivation](MODEL.md#finding-the-next-visible-change).

The sample counts above are targeted regression cases. They give no estimate of how frequently users encounter these faults.

## Verification gap

Running `make audit-authorities` on 1.0.12 reported **0 native fixture checks passed** and exited successfully. Its ordinary `make check` ran 164 fixtures. The new audit runs those fixtures, the contract checks and an independent non-empty model sweep. No live external ephemeris or service is involved.

The independent reference uses the host UTC calendar and long-double library sine and cosine applied directly to the NOAA expression. It tests the reading immediately before the reported millisecond and at that millisecond. The cycle suite samples each of the 146,097 days from 2000 through 2399, varying the time and longitude and including ±180°. A separate millisecond scan checks the two New Year transitions around 2024 at 200 starting times, at both precisions. Ten more scans check the final reachable instants. This tests implementation fidelity to the formula. It does not quantify astronomical error.

## Delivery

The old source record described an earlier copy of Common. Current provenance is recorded in [SOURCE.md](../SOURCE.md). The package contains only the clock and the illustrated guide. Both build profiles have zero external ELF imports and no declared runtime package requirements. The previous Common pin remains intact.

[Measurements](COMPARISON.md) · [Recorded checks](../FORENSIC-AUDIT.json) · [Reproduction](VALIDATION.md)
