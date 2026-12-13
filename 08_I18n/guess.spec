Name: guess
Version: 1.0
Release: alt1
Summary: Localized number guessing game
License: None
Group: Games/Puzzles

Packager: Petrov Nickolay <ndp1997forever@gmail.com>

Source: %name-%version.tar.gz

BuildRequires: gcc
BuildRequires: make
BuildRequires: gettext
BuildRequires: gettext-tools

%description
A number guessing game based on binary search.
Supports English and Russian languages using GNU Gettext.

%prep
%setup

%build
%configure --enable-nls
%make_build

%install
%makeinstall_std
%find_lang %name

%files -f %name.lang
%_bindir/guess

%changelog
* Sun Dec 13 2026 Petrov Nickolay <ndp1997forever@gmail.com> 1.0-alt1
- Initial build.
