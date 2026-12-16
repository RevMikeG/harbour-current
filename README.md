# Current

A native, privacy-first news reader for Sailfish OS. Development prototype; public beta candidate pending review and testing.

## Features

Personalised news, regional editions, followed topics and publications, full coverage, native article reading, optional publisher text retrieval and photographs, offline cache, sharing, English and German interfaces. Reading history and keyword learning stay on the device. Optional network requests reach publishers and GDELT; they are not anonymous. Experimental neural inference is not included in the ordinary build.

## Fresh build

Install the official Sailfish SDK with target SailfishOS-5.1.0.11-aarch64 and ensure sfdk is on PATH. On a Debian/Ubuntu host install:

```bash
sudo apt install git python3-cairosvg python3-pil g++ pkg-config qtbase5-dev
git clone --branch develop https://github.com/RevMikeG/harbour-current.git
cd harbour-current
```

Repository access is required while private. Run these commands from the checkout:

```bash
set -euo pipefail
python3 scripts/render-icons.py
python3 scripts/check-pulley-menus.py
for test in ranking stories semantic; do
    g++ -std=c++11 -Wall -Wextra "tests/${test}_test.cpp" -o "/tmp/current-${test}-test"
    "/tmp/current-${test}-test"
done
if command -v qmllint-qt5 >/dev/null 2>&1; then
    while IFS= read -r -d '' file; do qmllint-qt5 "$file"; done < <(find qml -name '*.qml' -print0)
else
    echo "NOT CHECKED: qmllint-qt5 unavailable"
fi
sfdk config target=SailfishOS-5.1.0.11-aarch64
sfdk build
RPM=RPMS/harbour-current-0.1.7-4.aarch64.rpm
test -s "$RPM"
sfdk check -s harbour "$RPM"
sfdk check -s rpmlint "$RPM"
sha256sum "$RPM"
```

The SDK build compiles ID-based English and German catalogues. No neural model, private API keys or extra libraries are needed for the normal build. Host Qt fixture tests supplement, not replace, Sailfish SDK/device verification.

## What was checked, and what was not

Version 0.1.0-7: author-reported device checklist 20/20; earlier reports in docs/testing. Version 0.1.0-8 failed device testing; 0.1.0-9 restores the validated 0.1.0-7 application sources. Recovery SDK and device verification pending. Experimental hardening fixtures are retained for separate development, not the recovery build. No claim of full Harbour or Silica compliance. Same-host HTTPS redirects for article retrieval only, best-effort article extraction, optional photographs, bounded image cache. DNS/network edge cases and malformed publisher content require further testing.

## Review and attribution

See AGENTS.md, docs/state.md and docs/findings.md. Review focus: page-stack gestures, four-item pulley menus, theme spacing, translation IDs and catalogues, network and database lifecycle, image decoding and cache limits. Device logs: run with QT_LOGGING_TO_CONSOLE=1. Development uses LLM-assisted source generation; human review remains necessary. Thanks to moWerk, Jolla and contributors to the Sailfish design corpus. Publication requires maintainer approval.

## Source directory
The directory contains 520 feeds: 22 original and 498 optional feeds with country and category metadata. Future optional sources require explicit activation, independently of the primary edition language. Existing source preferences are retained. RSS refresh concurrency is limited to four; optional GDELT discovery is separate. Country filtering and English/German country names are included. All 50 countries in the project's chosen European scope now have directory entries; individual live endpoint verification remains pending.

Custom subscriptions: Settings → News sources → Custom subscriptions (pulley). Add a direct HTTPS RSS/Atom URL and optional name; choose metadata and validate. Enable/disable from the main directory, edit metadata or remove from the custom list. Edit name and URL with feed validation. OPML import/export is via copy/paste text in Custom subscriptions; new imported entries stay disabled and are not network-validated during import. Existing entries are unchanged. Direct file picker integration is deferred. Same-host HTTPS redirects are supported during validation. Up to 200 custom feeds, stored locally.

News editions and languages: choose a primary country or International, UK region where applicable, and preferred languages. Optional/custom feeds retain existing opt-in behavior unless Only preferred languages is enabled. The Local view uses country metadata or selected UK region; International Local shows feeds labelled World. Discovery language remains English/German and independent of preferred languages. Refresh after changing settings. Selecting a country does not automatically enable optional feeds.

Politics, Education, Academia and Church are separate categories, available in the directory and custom subscription metadata. The 0.1.7-1 catalogue contains 523 candidate feeds; endpoint and rights review is ongoing.

Subscriptions: choose Subscriptions from the main edition selector, search enabled publications, and open a chronological single-feed view. Pull down to refresh only that feed. Explicit subscription browsing includes enabled feeds outside current language filters; hide-read preference applies. Three unavailable Church feeds removed; saved articles preserved.

Feed health: Settings → Feed health (also in the News sources pulley). View enabled feeds, last attempt and successful refresh, failure category and HTTP status; filter problems, refresh individual feeds or disable them. Diagnostics are local and do not trigger article ranking. Refresh totals describe the latest operation, not the entire catalogue.

## Experimental neural dependency sources

For neural development, use a recursive checkout:

```bash
git clone --branch develop --recurse-submodules https://github.com/RevMikeG/harbour-current.git
cd harbour-current
```

For an existing checkout:

```bash
git pull --ff-only origin develop
git submodule sync --recursive
git submodule update --init --recursive
git submodule status --recursive
```

ONNX Runtime and SentencePiece are real Git submodules pinned by the parent repository. Do not use `git submodule update --remote` for reproducible builds. The ordinary keyword-only RPM does not require these large source checkouts. Native compilation, transitive build dependencies, ABI/link verification, licence notices and checksummed E5 model acquisition remain separate steps. No model weights are committed. See docs/neural-audit-0.2.0-1.md.

### Native SDK build (experimental, not yet validated)

After recursive submodule checkout, configure the AArch64 SDK target and check compiler, CMake, Ninja and Python versions. Install missing SDK tools using the SDK package manager as needed. The ONNX Runtime source may require newer tool versions than the standard SDK provides; inspect its configure errors rather than silently changing dependency revisions.

```bash
sfdk config target=SailfishOS-5.1.0.11-aarch64
bash scripts/build-neural-host.sh sentencepiece
bash scripts/build-neural-host.sh onnxruntime
sfdk build-shell bash scripts/check-neural-libs.sh
```

Build directories and private staging live under .build/neural/. SentencePiece is built as PIC static library; ONNX Runtime is staged as a shared CPU library for initial link testing. These are development inputs only, not RPM contents. The ORT CMake build can download additional upstream manifest dependencies; a complete offline source build and binary reproducibility are not established. The probe tests SDK linking and runtime initialization only, not device inference or Harbour compliance. Build scripts intentionally refuse unexpected source revisions and dirty submodules. Set CURRENT_BUILD_JOBS to adjust the default two build jobs.

The host wrapper checks clean pinned Git submodules before entering the SDK; Git is not required inside the SDK for these wrapper checks. Upstream CMake dependencies may independently require additional tools.

### Standalone E5 inference (experimental)

Run on the host after both native libraries are staged:

```bash
python3 scripts/acquire-e5.py
sfdk build-shell bash scripts/build-e5-probe.sh
bash scripts/package-e5-probe.sh
```

The manifest pins Xenova/multilingual-e5-small at 761b726dd34fb83930e26aab4e9ac3899aa1fa78; SHA256 checks against published model/tokenizer hashes are mandatory. Model weights remain outside Git under .build/neural/model. Transfer .build/neural/current-e5-device-test.tar.gz to the physical AArch64 Jolla, extract in a user-owned directory, then run bash run-e5.sh with flight mode enabled. The SDK/QEMU ORT startup crash is unresolved, so do not run the ORT probe in QEMU. The native probe tests actual inference, finite normalized 384-dimensional embeddings, cross-language similarity ordering, repeatability, latency and peak RSS. This is a smoke test, not tokenizer parity or quality validation. No app RPM change.

## Licence

Copyright © 2026 Mike Green (RevMikeG).

Current is free and open-source software licensed under
the GNU General Public License, version 3 or, at your
option, any later version.

SPDX-License-Identifier: GPL-3.0-or-later

See [LICENSE](LICENSE) for the full licence text.

Third-party components retain their respective licences.
News articles, photographs and other publisher content
remain subject to their respective rights and licences.
