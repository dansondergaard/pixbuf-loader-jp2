Name:           gdk-pixbuf-loader-jp2
Version:        0.1.1
Release:        1%{?dist}
Summary:        JPEG 2000 loader for gdk-pixbuf
License:        LGPL-2.1-or-later
URL:            https://github.com/64kramsystem/pixbuf-loader-jp2
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  gcc
BuildRequires:  meson
BuildRequires:  pkgconfig(gdk-pixbuf-2.0)
BuildRequires:  pkgconfig(libopenjp2)
# gdk-pixbuf-query-loaders is probed by meson.build and used by the tests
BuildRequires:  gdk-pixbuf2

# The loader cache is refreshed by a file trigger in gdk-pixbuf2, which fires
# on anything installed under the loaders directory, so no scriptlets here.
Requires:       gdk-pixbuf2%{?_isa}

%description
OpenJPEG-based gdk-pixbuf loader with incremental loading support for
JPEG 2000 images (.jp2, .j2k, .j2c, .jpc, .jpf, .jpm, .jpx) in applications
such as Eye of GNOME, Eye of MATE and Caja.

%prep
%autosetup

%build
%meson
%meson_build

%check
%meson_test

%install
%meson_install

%files
%license COPYING
%doc README.md CHANGELOG.md
%{_libdir}/gdk-pixbuf-2.0/*/loaders/libpixbufloader-jp2.so

%changelog
* Mon Dec 14 2026 Dan Søndergaard <das@birc.au.dk> - 0.1.1-1
- Update to 0.1.1

* Mon Dec 14 2026 Dan Søndergaard <das@birc.au.dk> - 0.1.0-1
- Initial RPM package for AlmaLinux 8, 9 and 10
