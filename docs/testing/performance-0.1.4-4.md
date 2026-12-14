# Current 0.1.4-4 — Performance regression verification

Tested source revision: 4687fb1260c5180e4a8cbd42fe6fa9d21f06a34d.

Maintainer reports 23/23 PASS:

- PASS: Application installs and starts
- PASS: 288 feeds available
- PASS: The Telegraph removed from directory
- PASS: Belfast Telegraph remains available
- PASS: Existing source preferences retained
- PASS: Refresh completes successfully
- PASS: Secure feed redirects still work
- PASS: For You displays articles
- PASS: Headlines displays articles
- PASS: Local displays articles
- PASS: Following displays articles
- PASS: Saved articles remain available
- PASS: Saving and unsaving articles works
- PASS: More like this works
- PASS: Less like this works
- PASS: Read indicators update correctly
- PASS: Hide read articles works
- PASS: Enabling and disabling sources updates articles
- PASS: Changing news edition works
- PASS: Native article reader works
- PASS: Cover displays current headline
- PASS: Refresh remains responsive
- PASS: No new runtime QML errors

Maintainer-reported results, not independently reproduced. Quantitative post-change rebuild timings, individual endpoint verification, full sports checklist, redirect unit-test execution and exact RPM evidence remain outstanding. Next milestone: 0.1.5 business, science, culture and custom RSS.
