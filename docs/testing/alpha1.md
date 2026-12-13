# Current 0.1.0-1 — Alpha 1 validation

Date: 2026-12-13
Tested source: abeedfd73d566caa4bb292f7a31892bb744e3bd9
SDK: SailfishOS-5.1.0.11-aarch64
RPM SHA-256: 448a3eec9232761c7446068112ef3de2655ac7da6f7b1a23f6c56683c614a95e

Developer-reported results: ARM64 compilation, icon generation at all four resolutions, pulley menu checks, ranking/story/semantic mathematics tests and Harbour validation passed.

RPMLint: one error and three warnings (missing changelog, missing URL, unstripped binary and licence identifier warning); outstanding for release preparation.

## Device tests

- PASS: Application installs successfully
- PASS: Launcher icon displays correctly
- PASS: Application opens without a blank screen
- PASS: News articles populate
- PASS: Pull-down menu displays four items
- PASS: For you edition works
- PASS: Headlines edition works
- PASS: Local edition works
- PASS: Articles open in browser
- PASS: More like this / Less like this
- PASS: Full Coverage opens
- PASS: Save and remove saved articles
- PASS: Search cached headlines
- PASS: Follow topics and publications
- PASS: Change region and language
- PASS: Enable and disable individual sources
- PASS: Enable GDELT discovery
- PASS: Settings persist after restarting
- PASS: Cached news works offline
- PASS: Application cover displays correctly
- PASS: Portrait and landscape layouts

21/21 developer-reported device checks passed. Experimental neural inference was disabled; semantic mathematics tests do not validate native model inference. No public release approval implied.
