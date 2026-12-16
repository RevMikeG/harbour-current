# Building Current from source

## Supported build target

The validated target is:

- Sailfish OS 5.1.0.11
- AArch64
- Sailfish SDK 3.13.5

Previously used native build tools:

- GCC 13.4.0
- CMake 3.31.8
- Ninja 1.12.1
- Python 3.11.15

Other toolchain combinations have not been verified.

## Host prerequisites

Install the official Sailfish SDK and the AArch64 target.

Ensure sfdk is available on PATH.

On Debian or Ubuntu:

    sudo apt update
    sudo apt install git curl python3 python3-cairosvg \
        python3-pil g++ pkg-config qtbase5-dev

## Obtain the source

    git clone --branch develop --recurse-submodules \
        https://github.com/RevMikeG/harbour-current.git

    cd harbour-current

    git submodule sync --recursive
    git submodule update --init --recursive
    git submodule status --recursive

Repository access is required while development remains private.

For release builds, use the corresponding release tag instead
of the moving development branch.

Do not update submodules to arbitrary upstream revisions.

## Generate launcher icons

    python3 scripts/render-icons.py

## Configure the Sailfish target

    sfdk config target=SailfishOS-5.1.0.11-aarch64
    sfdk build-init

Check the SDK compiler and native build tools:

    sfdk build-shell bash -c \
        'g++ --version; cmake --version; ninja --version; python3 --version'

Install any missing build tools in the SDK target environment
before continuing.

## Build native dependencies

SentencePiece is compiled as a position-independent static library.

ONNX Runtime is compiled as a private shared CPU library.

    bash scripts/build-neural-host.sh sentencepiece
    bash scripts/build-neural-host.sh onnxruntime

The default native build concurrency is two jobs.

To increase concurrency on a suitable build machine:

    export CURRENT_BUILD_JOBS=4

The native build may fetch additional upstream dependencies
specified by the pinned ONNX Runtime source.

## Stage the neural runtime

    bash scripts/stage-neural-rpm.sh

This builds and stages the private worker library, ONNX Runtime
libraries and applicable licence notices.

Current uses the main application executable in a separate worker
mode. No separate executable is installed for neural inference.

## Source validation

    python3 scripts/check-translations.py
    python3 scripts/check-pulley-menus.py

    for test in ranking stories semantic; do
        g++ -std=c++11 -Wall -Wextra \
            "tests/${test}_test.cpp" \
            -o "/tmp/current-${test}-test"

        "/tmp/current-${test}-test"
    done

## Build the RPM

    sfdk build

The resulting RPM should appear in RPMS/.

## Validate the RPM

    VERSION=$(awk '/^Version:/ {print $2}' rpm/harbour-current.spec)
    RELEASE=$(awk '/^Release:/ {print $2}' rpm/harbour-current.spec)

    RPM="RPMS/harbour-current-${VERSION}-${RELEASE}.aarch64.rpm"

    test -s "$RPM"

    sfdk check -s harbour "$RPM"
    sfdk check -s rpmlint "$RPM"

    sha256sum "$RPM"

Generic rpmlint may report findings concerning private libraries,
library installation paths and licence identifiers.

These findings must be reviewed separately from Harbour validation.

## Model files

Model weights are not included in the source repository or RPM.

Users can download the model from the application's Intelligence
settings.

The model revision and expected SHA256 checksums are pinned in
the model manifest.

No AI API key is necessary.

## Reproducibility

Git submodules and model files are pinned.

Build tool versions and dependency manifests are recorded to
support repeatable source builds.

Byte-for-byte reproducibility has not yet been established.

## Device testing

SDK compilation and Harbour validation do not replace testing
on a physical Sailfish OS device.

Test both ordinary news reading and optional neural functionality.
