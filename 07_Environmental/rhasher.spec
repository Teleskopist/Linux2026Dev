Name: rhasher
Version: 1.0
Release: alt1
Summary: Interactive utility for calculating hashes
License: None
Group: Other

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

BuildRequires: gcc
BuildRequires: make
BuildRequires: librhash-devel
BuildRequires: libreadline-devel

%description
An interactive utility for calculating MD5, SHA1 and
Tiger Tree Hash digests of files and strings.

Supports hexadecimal and Base64 output and optional
Readline support.

%prep
%setup

%build
%configure --with-readline
%make_build

%install
%makeinstall_std

%check
make check

%files
%_bindir/rhasher

%changelog
* Sun Dec 13 2026 Petrov Nickolay <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
