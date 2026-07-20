# pixbuf-loader-jp2

GdkPixbuf JPEG2000 loader (OpenJPEG), forked from [ebassi/jp2-pixbuf-loader](https://github.com/ebassi/jp2-pixbuf-loader).

Adds incremental loading (`begin_load`/`load_increment`/`stop_load`) so eom/eog can display JPEG2000 images, which they refuse without it.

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
