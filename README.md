# Apparent Solar Clock

A sundial follows the apparent Sun. The difference from a uniform mean Sun is the equation of time. Axial tilt and orbital eccentricity produce a changing rate, so a longitude shift alone cannot reproduce the dial.

The InfiltratorOS clock resource `solar` implements the rules in the [Apparent Solar Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=13) from page 13
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Apparent Solar Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

Latitude is immaterial to meridian time. The solar disc need not be visible for a result. This compact expression omits a full ephemeris, Earth orientation and local observing conditions.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Apparent Solar.so` and `/System/Resources/Manuals/Clocks/Apparent Solar.pdf`. The package identifier remains `clock-solar`.
