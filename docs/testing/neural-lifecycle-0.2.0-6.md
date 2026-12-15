# Current 0.2.0-6 — physical Jolla lifecycle regression

2026-12-15. Maintainer reports all 15 device checklist items passed, following development revision d351dbb6525f467c53375b07c5319c8672c5aeab.

- PASS: Application starts normally
- PASS: Helper starts only when required
- PASS: Existing cache hits work
- PASS: Model loads on first cache miss
- PASS: Live neural recommendations work
- PASS: Helper shuts down after 60 seconds idle
- PASS: Helper restarts when new inference is required
- PASS: Recommendations remain available after idle shutdown
- PASS: No new inference scheduled while application is inactive
- PASS: Reset learning clears personalisation
- PASS: Reset learning clears embedding cache
- PASS: New feedback works after reset
- PASS: Helper termination triggers keyword fallback
- PASS: Missing-model fallback works on demand
- PASS: Ordinary installed Current remains unaffected

These are maintainer-reported functional results; raw logs, exact archive checksum, before/after RSS measurements and sustained battery consumption measurements were not supplied. Already queued jobs may finish while inactive. Shutdown uses bounded synchronous waits; worst-case responsiveness and protocol timeout handling remain unmeasured. No ordinary RPM changes or public release authorized.

Next: guarded related-story grouping, with separate semantic thresholds from recommendation scoring, time and lexical/entity safeguards, fixed representatives, keyword fallback and regression fixtures. Preserve lifecycle and privacy safeguards.
