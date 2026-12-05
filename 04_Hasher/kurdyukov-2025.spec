Name: kurdyukov
Version: 2025
Release: alt1
Summary: Magic Equations from IOCCC 2025
License: CC-BY-SA-4.0
Group: Games/Puzzles
Url: https://www.ioccc.org/2025/kurdyukov/
Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

BuildRequires: gcc

%description
Magic Equations by Ilya Kurdyukov, an IOCCC 2025 entry.
The program finds short mathematical expressions representing
target numbers using a given set of numbers and arithmetic operations.

%prep
%setup

%build
gcc %optflags -std=gnu17 -O3 prog.c -o kurdyukov

%install
install -D -m 755 kurdyukov %buildroot%_bindir/kurdyukov

%files
%_bindir/kurdyukov
%doc README.md LICENSE

%changelog
* Sat Dec 05 2026 Petrov Nickolay <ndp1997forever@gmail.com> 2025-alt1
- Initial build
