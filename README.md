# Apparent Solar Clock

This InfiltratorOS clock estimates local apparent solar time from the supplied Unix microsecond timestamp and longitude. Solar noon is approximately when the Sun crosses the local meridian. The calculation uses the compact NOAA equation of time.

For example, at 12:00 UTC and 15° east the longitude adds one hour. If the seasonal correction is +4 minutes, the display reads `13:04 SOL`. Enabling seconds adds a two-digit seconds field. Vertical layout puts each field and the SOL suffix on separate lines.

Supply a finite longitude between −180° and +180°, positive east. A missing location must be reported as unavailable. Zero is an explicit choice of Greenwich. Latitude, civil time zone and daylight saving do not adjust this reading. The model is an approximation.

[Illustrated guide](docs/GUIDE.pdf) · [Model and limits](docs/MODEL.md) · [Comparison with 1.0.12](docs/COMPARISON.md) · [Releases](https://github.com/Infiltrator-Projects/Clock-Solar/releases)

## Integration

| Property | Value |
| --- | --- |
| Stable ID | `solar` |
| Interface | Common clock provider v1, two C entry points |
| Installed module | `/System/Resources/Clocks/Apparent Solar Clock.so` |
| Installed manual | `/System/Resources/Documentation/Clock-Solar.pdf` |

The C++20 provider controls the notation and schedules the next visible change. It has no imported symbols, shared library dependencies or runtime package requirements. It uses no network connection or locale files. A compatible application loads the module.

## Build and test

Use Linux, a matching GCC and G++ toolchain with C++20 and LTO, GNU Make, Bash, Git, binutils and Debian build tools. The unchanged Common 1.19.98 submodule supplies the ABI, static archive and shared build tools. Initialise it manually or allow `make` to fetch it.

```sh
git submodule update --init --depth 1 -- common
make -j4
make -j4 audit-authorities
make -j4 sanitise
```

The default target builds `build/Apparent Solar Clock.so`. Both `make check` and `make verify` exercise the 164 original fixtures and the independent daily comparisons. The audit adds a full Gregorian cycle, year transitions and timestamp limits. See [validation](docs/VALIDATION.md) and [results](VALIDATION-RESULTS.json).

## Release and installation

In a clean committed checkout, `make release` needs an empty `dist/` directory. It creates two release assets, a portable amd64 Debian package and a text-only network installer. GitHub supplies the tag source archive separately. The release workflow builds, installs and removes the packages in an isolated root before publication.

To build and install for the current CPU, run the downloaded installer as an ordinary user.

```sh
bash clock-solar-1.0.13-native-installer.run --profile aggressive
```

The installer can provision missing build tools. It verifies both pinned source revisions, builds with `-O3`, LTO and two-pass profile feedback, checks the package and installs it with sudo. Add `--build-only --output DIRECTORY` to keep a checked package without installing it. The InfiltratorOS installation worker uses `--profile aggressive --system-package-mode`.

The package takes over its own module from `infiltrator-calendar-resources` using `Replaces`. The native version has the `+native1` suffix. Only the two files above are installed. The illustrated manual uses [GUIDE.json](docs/GUIDE.json) and the pinned Common renderer, with the diagram added after rendering. See [packaging](docs/PACKAGING.md).

## Engineering records

[Documentation](docs/README.md) · [Source history](SOURCE.md) · [Manifest](SOURCE-MANIFEST.json) · [Forensic review](docs/FORENSIC-AUDIT.md) · [GPL-3.0-or-later](LICENSE)
