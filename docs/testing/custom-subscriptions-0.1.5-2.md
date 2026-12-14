# Current 0.1.5-2 — Custom subscriptions and sorting verification

Tested source revision: 887db47e0c23d272847434b8648dd50861a190d3.

Maintainer supplied an explicit 31/31 passing device checklist:

- PASS: Application installs and starts
- PASS: 379 built-in feeds retained
- PASS: Existing source preferences retained
- PASS: Countries sorted alphabetically
- PASS: All countries remains first
- PASS: Publications sorted alphabetically
- PASS: Categories sorted alphabetically
- PASS: All categories remains first
- PASS: German alphabetical ordering works
- PASS: Country and category filters combine
- PASS: Custom subscriptions page opens
- PASS: Add custom subscription page opens
- PASS: Valid RSS feed accepted
- PASS: Valid Atom feed accepted
- PASS: Publication name automatically detected
- PASS: Manually entered publication name retained
- PASS: Invalid URL rejected
- PASS: Non-RSS webpage rejected
- PASS: Duplicate subscription rejected
- PASS: Custom publication appears in alphabetical directory
- PASS: Custom publication retrieves articles
- PASS: Custom feed can be enabled and disabled
- PASS: Custom feed metadata can be edited
- PASS: Custom subscription persists after restart
- PASS: Custom subscription removal works
- PASS: Existing feeds remain functional
- PASS: Native article reader works
- PASS: Secure redirects for existing feeds still work
- PASS: Refresh remains responsive
- PASS: Portrait and landscape layouts
- PASS: No new runtime QML errors

Maintainer-reported device results, not independently reproduced. Exact RPM checksum, Harbour validator output and independent security testing were not supplied. Direct HTTPS validation remains limited to nonredirecting URLs; DNS private-address protections, OPML import/export and editing existing subscription names/URLs remain outstanding. Preserve all 379 built-in feeds, existing preferences, alphabetical ordering, article caching and bounded refresh behaviour.
