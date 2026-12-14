# Current 0.1.0-6 — reading experience verification

2026-12-14. Tested source revision: 73e0c8abac7289d41b80e107de66c1cd8ac1ce2b.

RevMikeG reported all 27 checklist items passed. Initial report that automatic loading failed was withdrawn after enabling the opt-in setting; automatic loading was confirmed working without a source change.

- PASS: Application installs and starts normally
- PASS: Automatic article loading disabled by default
- PASS: Enable automatic article loading
- PASS: Publisher article loads automatically
- PASS: Disable automatic loading
- PASS: Manual article loading still works
- PASS: Reading font size persists between articles
- PASS: Reading font size persists after restart
- PASS: Relative publication times display correctly
- PASS: Read article indicators appear
- PASS: Hide read articles works
- PASS: Saved articles remain visible
- PASS: Read articles return when filtering disabled
- PASS: Native sharing dialogue opens
- PASS: Shared article link is correct
- PASS: Copy article link still works
- PASS: Improved news photograph layout
- PASS: Article photograph proportions display correctly
- PASS: Cancel cache deletion using remorse
- PASS: Clear photograph cache successfully
- PASS: Image downloads disabled after cache deletion
- PASS: Re-enable photograph downloads
- PASS: Offline article reading still works
- PASS: Settings persist after restart
- PASS: Portrait and landscape layouts
- PASS: Four-item pulley limit retained
- PASS: No new runtime QML errors

User-reported device results, not independently reproduced. Exact package checksum and Harbour validator output have not been supplied in this report. Malformed image handling, cache eviction boundaries, network security edge cases, catalogue localisation, publisher-page image discovery and independent screenshot review remain outstanding.
