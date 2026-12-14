# Current 0.1.7-4 — Feed health verification

2026-12-14. Tested source revision 8293bbc18d00f489faf9b49b453679c73425ac2a.

Maintainer supplied 32/32 PASS:

- PASS: Application installs and starts
- PASS: 520 built-in feeds retained
- PASS: Existing source preferences retained
- PASS: Feed health page opens from Settings
- PASS: Feed health page opens from News sources
- PASS: Enabled subscriptions displayed
- PASS: Publications sorted alphabetically
- PASS: Successful feed status displayed
- PASS: Last successful refresh displayed
- PASS: Last retrieval attempt displayed
- PASS: HTTP response code displayed
- PASS: Failed feed status displayed
- PASS: Human-readable failure reason displayed
- PASS: Not-yet-refreshed status displayed
- PASS: Retrying status displayed during automatic retry
- PASS: Problematic feeds filter works
- PASS: Individual publication opens from health page
- PASS: Individual publication refresh works
- PASS: Only selected feed refreshed
- PASS: Disable subscription remorse action works
- PASS: Disabled publication removed from health list
- PASS: Health records persist after restart
- PASS: Refresh summary counts displayed correctly
- PASS: Automatic startup refresh works
- PASS: Existing subscription browsing works
- PASS: Existing saved articles retained
- PASS: Existing personalisation remains functional
- PASS: Refresh remains responsive
- PASS: German subscription page translations work
- PASS: German feed health translations work
- PASS: Portrait and landscape layouts
- PASS: No new runtime QML errors

Maintainer additionally confirmed every 0.1.7-3 device check, closing the outstanding German translation check. Both builds now have 32/32 maintainer-reported passes, zero failures or unconfirmed checklist items. Results not independently reproduced. Exact RPM checksum and Harbour validator output not supplied. Full endpoint and publisher rights audit, controlled retry exhaustion tests and networking security review remain outstanding. Next milestone: 0.2.0-1 audit of experimental E5 backend and reproducible native dependencies. Preserve keyword fallback and validated application behavior. No public release authorised.
