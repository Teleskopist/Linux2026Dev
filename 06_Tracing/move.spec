Name: move
Version: 1.0
Release: alt1
Summary: File moving utility with deletion protection
License: None
Group: Other

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

BuildRequires: gcc
BuildRequires: make
BuildRequires: strace
BuildRequires: /proc

%description
A file moving utility with error handling and automated
system call error injection tests.

Includes a shared library for protecting files from
deletion and a safemove wrapper using LD_PRELOAD.

%prep
%setup

%build
make

%install
make install DESTDIR=%buildroot \
    prefix=%_prefix \
    bindir=%_bindir \
    libdir=%_libdir

%check
make test

%files
%_bindir/move
%_bindir/safemove
%dir %_libdir/move
%_libdir/move/libprotect.so
%doc README

%changelog
* Sat Dec 05 2026 Petrov Nickolay <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
