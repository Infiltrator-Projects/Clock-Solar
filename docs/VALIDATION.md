# Verification procedure

From a checkout with the pinned submodule, run these commands.

```sh
sha256sum -c docs/PROVIDER.sha256
sha256sum -c docs/RELEASE.sha256
make -j4 audit-authorities
make -j4 sanitise
```

The audit includes `make check`. To inspect the original, build the harness here, extract the old package and call `build/clock-contract "/absolute/path/to/Apparent Solar Clock.so" --baseline --model`. Expect a nonzero exit for the documented timing defects on 1.0.12. Baseline mode permits the old behaviour for direct null provider and non-finite arguments in the basic suite.

| Checks per module | Count |
| --- | ---: |
| Original reference and accuracy fixtures | 84 + 80 |
| Daily and signed-limit displays | 346,392 |
| Daily and signed-limit timers | 173,196 |
| Additional model displays | 584,388 |
| Additional model timers | 292,194 |
| New Year scans and last-instant scans | 800 + 10 |
| Short-buffer rejections with all output preserved | 368 |
| Calls across eight concurrent threads | 160,000 |

The daily suite covers every second of a UTC day with varying microseconds and a further 22 timestamp cases under nine offsets. Both display modes and both layouts are covered. The direct provider and the Common public loader are tested. The reference comparison uses no implementation headers.

The independent reference uses the host UTC calendar and long-double library sine and cosine applied directly to the NOAA expression. It tests the reading immediately before the reported millisecond and at that millisecond. The cycle suite samples each of the 146,097 days from 2000 through 2399, varying the time and longitude and including ±180°. A separate millisecond scan checks the two New Year transitions around 2024 at 200 starting times, at both precisions. Ten more scans check the final reachable instants. This tests implementation fidelity to the formula. It does not quantify astronomical error.

## Packaging and limits

The workflow runs `make release`, builds the aggressive package through the generated installer and checks the stripped binaries inside both Debian archives. In a temporary dpkg root it checks transfer from the legacy package, upgrade, removal in both orders and purge. It verifies the PDF against the reviewed copy. The separate sanitizer module exercises the daily suite and never ships.

See the [machine-readable record](../VALIDATION-RESULTS.json) and [workflow](https://github.com/Infiltrator-Projects/Clock-Solar/actions/workflows/release.yml). The local measurements cover Linux x86-64. They do not cover a live InfiltratorOS desktop, other processors or physical clock accuracy.
