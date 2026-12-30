# Apparent Solar Clock

A sundial follows the apparent Sun. The difference from a uniform mean Sun is the equation of time. Axial tilt and orbital eccentricity produce a changing rate, so a longitude shift alone cannot reproduce the dial.

The InfiltratorOS clock resource `solar` implements the [Apparent Solar Clock reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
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
