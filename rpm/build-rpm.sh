#!/bin/sh
# Build the RPM from the committed HEAD. Run on AlmaLinux 8/9/10 (or a container/mock
# of it, with the CRB repo enabled) with: dnf install rpm-build meson gcc gdk-pixbuf2-devel openjpeg2-devel
set -eu

cd "$(dirname "$0")/.."
spec=rpm/gdk-pixbuf-loader-jp2.spec
name=gdk-pixbuf-loader-jp2
version=$(rpmspec -q --qf '%{version}\n' "$spec" | head -n 1)
top=$(pwd)/rpmbuild

mkdir -p "$top/SOURCES"
git archive --prefix="$name-$version/" -o "$top/SOURCES/$name-$version.tar.gz" HEAD
rpmbuild -ba --define "_topdir $top" "$spec"
echo "Packages in $top/RPMS and $top/SRPMS"
