Name: harbour-current
Version: 0.1.0
Release: 1
Summary: Personalised news for Sailfish OS
License: Apache-2.0
Source0: %{name}-%{version}.tar.gz
BuildRequires: pkgconfig(sailfishapp)
BuildRequires: pkgconfig(Qt5Quick)
BuildRequires: pkgconfig(Qt5Network)
BuildRequires: pkgconfig(Qt5Sql)
BuildRequires: desktop-file-utils
Requires: sailfishsilica-qt5
%description
Native news application with local keyword-based recommendations.
%prep
%setup -q
%build
%qmake5
%make_build
%install
%make_install
%files
%{_bindir}/%{name}
%{_datadir}/%{name}
%{_datadir}/applications/%{name}.desktop
