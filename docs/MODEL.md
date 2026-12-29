# Apparent solar time

The implemented approximation follows the [NOAA Global Monitoring Laboratory solar equations](https://gml.noaa.gov/grad/solcalc/solareqns.PDF). A positive longitude lies east of Greenwich. The application must supply a finite longitude in the inclusive interval [−180°, +180°]. If the longitude is unknown the clock is unavailable. Never substitute zero for an unknown value. The metadata requires longitude only. Supply a finite latitude argument for the ABI.

## From a Unix timestamp to a reading

For any signed 64-bit Unix microsecond timestamp, split at UTC midnight using floor division. Reduce the whole-day count modulo 146,097 to find the proleptic Gregorian day of year and leap status. This avoids a platform date conversion inside the module. Let `d` be the zero-based day of year, `t` the seconds since UTC midnight including the fractional part, and `N` the length of this UTC year in days.

```text
g = 2π × (d + t / 86,400 − 0.5) / N
E = 229.18 × (0.000075 + 0.001868 cos(g) − 0.032077 sin(g)
              − 0.014615 cos(2g) − 0.040849 sin(2g))
apparent seconds = (t + 240 × longitude in degrees + 60 × E) mod 86,400
```

The equation of time `E` is in minutes. Reduce `g` to within π/4 of the nearest quadrant, evaluate sine and cosine with degree 17 and 16 polynomials and recover the second harmonic by double-angle identities. Only this bounded annual phase is needed. The implementation retains the final sum in extended precision before taking the whole microsecond. Floating-point contraction is disabled for the module.

Display whole hours, minutes and optional seconds, truncating down, followed by `SOL`. Civil UTC offset, daylight saving and latitude do not enter the formula. No leap seconds, terrain, atmospheric refraction or measured Earth rotation are modelled. This approximation cannot establish the exact observed transit time. Results extremely close to a display boundary can depend on floating-point rounding.

## Finding the next visible change

The timer returns the first positive whole millisecond at which the displayed field changes. It compares numeric seconds or minutes directly. Between changes of year the derivative of the correction in seconds per second has absolute value at most

```text
(229.18 × 60 × 2π / (365 × 86,400))
× (0.001868 + 0.032077 + 2 × (0.014615 + 0.040849)) < 0.0004
```

The apparent time advances throughout that interval. Over 2 or 61 seconds the correction can shift a predicted boundary by at most 0.8 or 24.4 milliseconds. Search a margin of 2 or 26 milliseconds around the prediction, allowing for rounding. The midnight wrap changes the label in the same manner as any other whole-unit boundary.

When `N` changes at 1 January, the annual approximation has a small discontinuity. The reading may change, return to its former value and change again. In that case search the old year first, test the first sample in the new year, then search the remainder. Limit probes to representable timestamps. Return failure with the output untouched if no reachable future millisecond changes the label.
