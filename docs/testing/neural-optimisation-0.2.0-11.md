# Current 0.2.0-11 validation

Date: 15 December 2026
Architecture: AArch64
Target: Sailfish OS 5.1.0.11

## Packaging

PASS: Harbour validation, no errors or warnings
PASS: Production binaries stripped
PASS: Private worker SONAME
PASS: Exported neural worker entry point
PASS: GUI independent of neural runtime dependencies

Previous RPM: 7248310 bytes
Current RPM: 6636519 bytes
Reduction: 611791 bytes (8.44%)

## Device regression testing

24 passed, 0 failed.

All existing functionality, neural inference, embedding
cache, semantic recommendations, story grouping,
worker lifecycle, localisation, offline reading and
application responsiveness validated.

## Outstanding

- Runtime memory and CPU measurements
- Battery impact assessment
- Six generic RPM lint private-library errors
- One generic RPM lint licence warning
- Complete third-party and model licensing audit
- Fresh-checkout build reproducibility
