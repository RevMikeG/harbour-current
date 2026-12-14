# Current 0.1.6-2 — Startup and refresh reliability verification

2026-12-14. Tested source revision 9786936bb3bcdef0fccfd270ea83f158636f18f4.

Maintainer supplied 17/17 passing device checks:

- PASS: Application installs and starts
- PASS: Cached articles displayed on startup
- PASS: Initial automatic refresh delayed
- PASS: Automatic refresh completes successfully
- PASS: No premature refresh failure warning
- PASS: Manual refresh works
- PASS: Repeated manual refreshes work
- PASS: 379 built-in feeds retained
- PASS: Existing custom subscriptions retained
- PASS: Existing source preferences retained
- PASS: International editions remain functional
- PASS: Multilingual preferences remain functional
- PASS: Secure redirects still work
- PASS: Saved articles retained
- PASS: Personalisation remains functional
- PASS: Refresh remains responsive
- PASS: No new runtime QML errors

Maintainer-reported device results, not independently reproduced. The original intermittent startup failure's precise cause remains unconfirmed. Forced transient failures, retry exhaustion, Retry-After handling and concurrency under delayed retries have not been explicitly exercised in supplied evidence. GDELT has diagnostics but no automatic retry. Exact RPM checksum and Harbour validator output not supplied. Next milestone: 0.1.7 Politics, Education, Academia and Church. Preserve all 379 built-in feeds and validated functionality.
