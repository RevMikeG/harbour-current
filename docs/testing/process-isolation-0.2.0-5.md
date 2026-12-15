# Current 0.2.0-5 — physical Jolla integration regression

2026-12-15. Maintainer-reported device results for process-isolated development bundle following c9310a1. All 12 checklist items passed.

- PASS: Current interface displays correctly
- PASS: For You displays articles
- PASS: Reading articles works
- PASS: More like this works
- PASS: Less like this works
- PASS: Live neural inference appears in log
- PASS: Interface remains responsive
- PASS: Cache hits appear after restarting
- PASS: Helper termination leaves Current running
- PASS: Keyword fallback works
- PASS: Missing-model fallback works
- PASS: Ordinary installed Current remains unaffected

Earlier screenshots confirm semantic readiness, successful feed refresh and 610 article rows rebuilt in 123 ms. The previous OpenGL startup abort was not reproduced. Actual helper termination and fallback, cache reuse and interface responsiveness are maintainer-reported; no raw timing or process logs supplied for these checks. The test does not quantify recommendation quality, sustained battery use, whole-app memory, cache reset, idle helper shutdown or protocol timeout handling. Exact archive checksum not supplied. Ordinary installed RPM remains unaffected. No release authorized.

Next: lazy helper startup, idle memory reclamation and reset/cache lifecycle, followed by guarded related-story grouping, settings and packaging validation.
