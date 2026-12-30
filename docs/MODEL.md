# Apparent Solar Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

A sundial follows the apparent Sun. The difference from a uniform mean Sun is the equation of time. Axial tilt and orbital eccentricity produce a changing rate, so a longitude shift alone cannot reproduce the dial.

Compute the apparent seconds in the solar chapter at the actual UTC instant. Reduce modulo 86400, floor to whole seconds and decompose in base 60. Inverse lookup on a selected date requires solving for the UTC instant where the unwrapped apparent time reaches the target. Bracket the root, recomputing the correction at each trial. Search the same way for the next visible bucket.
