# pixbuf-loader-jp2

GdkPixbuf JPEG2000 loader (OpenJPEG), forked from [ebassi/jp2-pixbuf-loader](https://github.com/64kramsystem/pixbuf-loader-jp2/jp2-pixbuf-loader). Supports incremental loading and has packages built for AlmaLinux and Debian.

## Build

```
meson build && ninja -C build install
```

## Debian package

The repository includes Debian packaging for `gdk-pixbuf-loader-jp2`. Package installation and
removal refresh the gdk-pixbuf loader cache, so the loader file remains owned and upgradeable through
dpkg rather than being copied directly into `/usr`.

```bash
DEB_BUILD_OPTIONS=nocheck dpkg-buildpackage -b -uc -us
```

## RPM package (AlmaLinux 8, 9, 10)

An RPM spec lives in `rpm/`. The package contains only the loader module; the gdk-pixbuf2 file trigger
refreshes the loader cache on install, upgrade and removal.

```bash
sudo dnf config-manager --set-enabled crb   # "powertools" on EL8; meson and openjpeg2-devel are there
sudo dnf install rpm-build meson gcc gdk-pixbuf2-devel openjpeg2-devel
rpm/build-rpm.sh
```

The script archives the committed `HEAD` and writes packages to `rpmbuild/RPMS/` and `rpmbuild/SRPMS/`.

## CI packages

The `Packages` GitHub Actions workflow builds the RPMs (AlmaLinux 8, 9, 10) and the Debian package
(Ubuntu 24.04) on every push and uploads them as artifacts. Pushing a `v*` tag also attaches them to a
GitHub release.
