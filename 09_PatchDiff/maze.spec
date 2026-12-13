Name: maze
Version: 1.0
Release: alt1
Summary: Random maze generator
License: None
Group: Other

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

Patch0: 01-size.patch
Patch1: 02-symbol.patch
Patch2: 03-seed.patch

BuildRequires: gcc
BuildRequires: make
BuildRequires: patch

%description
Random maze generator based on randomized depth-first search.
Includes four versions demonstrating incremental patches:
configurable size, custom characters and random seed.

%prep
%setup

cp %{PATCH0} 01-size.patch
cp %{PATCH1} 02-symbol.patch
cp %{PATCH2} 03-seed.patch

%build
%make_build

%install
install -D -m 755 maze %buildroot%_bindir/maze
install -D -m 755 maze1 %buildroot%_bindir/maze1
install -D -m 755 maze2 %buildroot%_bindir/maze2
install -D -m 755 maze3 %buildroot%_bindir/maze3

%check
make run

./maze3 42 '.#' 6 > first.txt
./maze3 42 '.#' 6 > second.txt
cmp first.txt second.txt
rm first.txt second.txt

%files
%_bindir/maze
%_bindir/maze1
%_bindir/maze2
%_bindir/maze3

%changelog
* Sun Dec 13 2026 Petrov Nickolay <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
