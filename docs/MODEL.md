# Apparent Solar Clock · model

[Reference manual, reconstruction and verification (PDF)](GUIDE.pdf)

A sundial follows the apparent Sun. The difference from a uniform mean Sun is the equation of time. Axial tilt and orbital eccentricity produce a changing rate, so a longitude shift alone cannot reproduce the dial.

Compute the apparent seconds in the solar chapter at the actual UTC instant. Reduce modulo 86400, floor to whole seconds and decompose in base 60. Inverse lookup on a selected date requires solving for the UTC instant where the unwrapped apparent time reaches the target. Bracket the root, recomputing the correction at each trial. Search the same way for the next visible bucket.
