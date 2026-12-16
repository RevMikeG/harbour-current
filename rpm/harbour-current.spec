Name: harbour-current
Version: 0.2.0
Release: 13
Summary: Personalised news for Sailfish OS
License: GPL-3.0-or-later AND Apache-2.0 AND MIT AND BSD-3-Clause
URL: https://github.com/RevMikeG/harbour-current
Source0: %{name}-%{version}.tar.gz
BuildRequires: pkgconfig(sailfishapp)
BuildRequires: pkgconfig(Qt5Quick)
BuildRequires: pkgconfig(Qt5Network)
BuildRequires: pkgconfig(Qt5Sql)
ExclusiveArch: aarch64
BuildRequires: desktop-file-utils
BuildRequires: qt5-qttools-linguist
Requires: sailfishsilica-qt5

# Private application libraries must not export system dependencies.
%global __provides_exclude_from ^%{_datadir}/%{name}/lib/.*$
%global __requires_exclude ^libonnxruntime.*$
%description
Native news application with optional local neural
recommendations and semantic story grouping.
%prep
%setup -q
%build
%qmake5 CONFIG+=current_e5
%make_build
# The native dependencies are built from pinned submodules before sfdk build.
test -f neural-stage/lib/libonnxruntime.so.1
test -f neural-stage/lib/libcurrent-neural.so
%install
%{__make} install INSTALL_ROOT="%{buildroot}"
mkdir -p "%{buildroot}%{_datadir}/%{name}/lib" "%{buildroot}%{_datadir}/%{name}/licenses"
cp -a neural-stage/lib/. "%{buildroot}%{_datadir}/%{name}/lib/"
chmod 755 "%{buildroot}%{_datadir}/%{name}/lib"
chmod 755 "%{buildroot}%{_datadir}/%{name}/licenses"
find "%{buildroot}%{_datadir}/%{name}/lib" -type f -exec chmod 644 {} +
cp -a neural-stage/licenses/. "%{buildroot}%{_datadir}/%{name}/licenses/"
install -m644 LICENSE "%{buildroot}%{_datadir}/%{name}/licenses/Current-LICENSE"

mkdir -p "%{buildroot}%{_datadir}/%{name}/translations"
for lang in en de; do
    lrelease -idbased "translations/harbour-current-$lang.ts" -qm "%{buildroot}%{_datadir}/%{name}/translations/harbour-current-$lang.qm"
done
# Strip installed production binaries only.
strip --strip-unneeded "%{buildroot}%{_bindir}/%{name}"

for lib in "%{buildroot}%{_datadir}/%{name}/lib/"*; do
    if test -f "$lib" && test ! -L "$lib"; then
        strip --strip-unneeded "$lib"
    fi
done

# Verify that the dynamically loaded worker entry survives.
nm -D "%{buildroot}%{_datadir}/%{name}/lib/libcurrent-neural.so" | grep ' current_neural_main$'

# The ordinary GUI must remain independent of ONNX Runtime.
if readelf -d "%{buildroot}%{_bindir}/%{name}" | grep -Ei 'NEEDED.*(onnxruntime|sentencepiece|libcurrent-neural)'; then
    echo "FAIL: unexpected neural GUI dependency"
    exit 1
fi

%files
%{_bindir}/%{name}
%{_datadir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/86x86/apps/%{name}.png
%{_datadir}/icons/hicolor/108x108/apps/%{name}.png
%{_datadir}/icons/hicolor/128x128/apps/%{name}.png
%{_datadir}/icons/hicolor/172x172/apps/%{name}.png

%changelog
* Wed Dec 16 2026 Current contributors - 0.2.0-12
- Add native verified model downloads, cancellation and removal
- Gate installed neural worker on model integrity
- Add dedicated intelligence settings page

* Tue Dec 15 2026 Current contributors - 0.2.0-11
- Strip installed production binaries and private libraries
- Add private neural worker SONAME
- Verify worker entry point and GUI dependency isolation

* Tue Dec 15 2026 Current contributors - 0.2.0-10
- Launch isolated neural worker through the main application executable
- Load private inference library only in worker mode
- Correct private library dependency metadata and permissions


* Tue Dec 15 2026 Current contributors - 0.2.0-9
- Integrate opt-in local neural helper and private runtime; AArch64 packaging candidate

* Mon Dec 14 2026 Current contributors - 0.1.7-4
- Add persistent feed health diagnostics, targeted refresh and failure summaries

* Mon Dec 14 2026 Current contributors - 0.1.7-3
- Add individual subscription browsing and targeted refresh
- Remove three unavailable church feeds

* Mon Dec 14 2026 Current contributors - 0.1.7-2
- Correct Christian Today RSS URL and trial three church feed endpoint corrections

* Mon Dec 14 2026 Current contributors - 0.1.7-1
- Add 144 optional politics, education, academia and church feed candidates
- Extend translated category selection and custom/OPML metadata validation

* Mon Dec 14 2026 Current contributors - 0.1.6-2
- Defer automatic startup refresh and retry transient RSS failures
- Distinguish timeouts, oversized responses and discovery failures in diagnostics

* Mon Dec 14 2026 Current contributors - 0.1.6-1
- Add international country editions and multilingual preferences

* Mon Dec 14 2026 Current contributors - 0.1.5-3
- Add OPML text exchange, bounded preview and import
- Validate custom subscription name and URL changes with bounded redirects

* Mon Dec 14 2026 Current contributors - 0.1.5-2
- Sort country, category and publication names
- Add locally stored custom RSS/Atom subscriptions with HTTPS validation

* Mon Dec 14 2026 Current contributors - 0.1.5-1
- Add 91 optional business, science and culture feed candidates

* Mon Dec 14 2026 Current contributors - 0.1.4-4
- Cache article model per change notification and separate refresh state signals
- Remove The Telegraph feed returning HTTP 402

* Mon Dec 14 2026 Current contributors - 0.1.4-3
- Follow bounded HTTPS same-publisher redirects and explicit Register migration

* Mon Dec 14 2026 Current contributors - 0.1.4-2
- Log per-feed HTTP and XML failures without changing concurrency

* Mon Dec 14 2026 Current contributors - 0.1.4-1
- Add 64 optional sports feeds

* Mon Dec 14 2026 Current contributors - 0.1.3-1
- Add 71 optional technology feeds including Jolla and Sailfish OS

* Mon Dec 14 2026 Current contributors - 0.1.2-6
- Add 60 optional mainstream European news feeds in one collection

* Mon Dec 14 2026 Current contributors - 0.1.2-5
- Add four optional feeds and translated country entries for Slovakia, Albania, San Marino and Liechtenstein

* Mon Dec 14 2026 Current contributors - 0.1.2-4
- Add 11 optional feeds and 10 translated country entries

* Mon Dec 14 2026 Current contributors - 0.1.2-3
- Add 13 optional European feeds and 11 translated country entries

* Mon Dec 14 2026 Current contributors - 0.1.2-2
- Add 20 optional European news feeds and translated country filter

* Mon Dec 14 2026 Current contributors - 0.1.2-1
- Add 24 optional European newspaper and broadcaster feeds

* Mon Dec 14 2026 Current contributors - 0.1.1-2
- Fix SearchPage QML syntax error reported on device

* Mon Dec 14 2026 Current contributors - 0.1.1-1
- Add searchable source directory metadata and opt-in multilingual sources
- Limit concurrent RSS feed requests to four

* Mon Dec 14 2026 Current contributors - 0.1.0-10
- Batch feed database writes and publish article updates at refresh completion
- Add content-free timing diagnostics

* Mon Dec 14 2026 Current contributors - 0.1.0-9
- Restore validated 0.1.0-7 application sources following 0.1.0-8 regressions

* Mon Dec 14 2026 Current contributors - 0.1.0-8
- Harden feed redirects, image cache and publisher metadata handling
- Add translation annotations, regression fixtures and native layout refinements

* Mon Dec 14 2026 Current contributors - 0.1.0-7
- Add English and German ID-based interface catalogues

* Mon Dec 14 2026 Current contributors - 0.1.0-6
- Persist reader preferences, relative publication times and read filtering
- Add native sharing, photograph cache clearing and adaptive photo sizing

* Mon Dec 14 2026 Current contributors - 0.1.0-5
- Display cached summaries, dates and optional feed photographs

* Mon Dec 14 2026 Current contributors - 0.1.0-4
- Add optional publisher text retrieval and offline cache

* Mon Dec 14 2026 Current contributors - 0.1.0-3
- Pass the navigation stack explicitly and record opens after activation

* Sun Dec 13 2026 Current contributors - 0.1.0-2
- Add native feed article reader
