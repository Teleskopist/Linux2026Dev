Name: libbuf
Version: 1.0
Release: alt1
Summary: Growable memory buffers for C99
License: Unlicense
Group: Other

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz
Url: https://github.com/skeeto/growable-buf

BuildRequires: gcc
BuildRequires: make
BuildRequires: pkgconfig
BuildRequires: libcheck-devel

%description
A growable memory buffer library for C99.
Provides dynamically resizable arrays using macros.

%package devel
Summary: Development files for libbuf
Group: Other
Requires: %name = %version-%release

%description devel
Header and linker files required to develop
applications using libbuf.

%prep
%setup

%build
%configure --disable-static
%make_build

%install
%makeinstall_std
rm -f %buildroot%_libdir/libbuf.la

%check
make check

%files
%_libdir/libbuf.so.*
%doc README.md UNLICENSE

%files devel
%_libdir/libbuf.so
%_includedir/buf.h

%changelog
* Sun Dec 13 2026 Petrov Nickolay <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
