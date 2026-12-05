Name: range
Version: 1.0
Release: alt1
Summary: Command-line arithmetic progression generator
License: Other
Group: Other

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

BuildRequires: gcc
BuildRequires: make
BuildRequires: gdb
BuildRequires: /proc

%description
A command-line utility that generates arithmetic progressions
similarly to Python's range function.
Supports custom start, stop and step values.

%prep
%setup

%build
make

%check
make test

%install
install -D -m 755 range %buildroot%_bindir/range

%files
%_bindir/range

%changelog
* Sat Dec 05 2026 Your Name <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
