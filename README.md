# pixbuf-loader-jp2

GdkPixbuf JPEG2000 loader (OpenJPEG), forked from [ebassi/jp2-pixbuf-loader](https://github.com/ebassi/jp2-pixbuf-loader).

Adds incremental loading (`begin_load`/`load_increment`/`stop_load`) so eom/eog can display JPEG2000 images, which they refuse without it.

## Build

```
meson build && ninja -C build install
```
