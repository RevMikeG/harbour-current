# Findings

## 2026-12-14 — Sailfish source audit
Confirmed (source inspection): application already uses Silica ApplicationWindow and page stack, Theme colours, native lists and four-item maximum pulley policy. Prior cover contained only the name; settings and explanation lacked scroll decorators; article rows had no explicit minimum touch size. Changes add headline cover, row sizing, decorators, empty states and reset remorse. Reference: https://github.com/moWerk/sailfish-rag/blob/main/SailfishOS/AGENTS.md sections 5–7. Not checked: rendered behaviour, QML parser/runtime, actual theme contrast or touch geometry. Translation ID migration remains outstanding. No claim of full compliance.

Reported (RevMikeG, 2026-12-13): Alpha 1 SDK build and Harbour validation passed; 21 device checks passed. See testing/alpha1.md for evidence and package checksum. Alpha 2 is not covered by those results.

## 2026-12-14 — Reader navigation regression
Reported device log: NewsPage.qml:35: ReferenceError: pageStack is not defined. Source inspection confirms feedback ran before navigation. Fix passes the ApplicationWindow pageStack explicitly through reader, search and coverage pages; records opening only when the reader becomes active. Device verification pending.

- 2026-12-14: RevMikeG reports 12/12 navigation regression checks passed on 0.1.0-3, including no pageStack errors in runtime logs. See docs/testing/alpha2-navigation.md. Other verification gates remain open.

- 2026-12-14: RevMikeG reports all 14 publisher-reader device checks passed on 0.1.0-4. See docs/testing/alpha2-publisher-reader.md. Offline cache and BBC/Guardian extraction now reported working; security edge-case fixtures and exact package validation evidence remain outstanding.

- 2026-12-14: RevMikeG reports 18/18 photograph and presentation device checks passed on 0.1.0-5, including offline images, settings persistence, both orientations, ambience and reader regression. See docs/testing/alpha2-photographs.md. Cache eviction, malformed image and network edge-case fixtures, exact package validation evidence and independent screenshot review remain outstanding.

- 2026-12-14: RevMikeG reports all 27 reading-experience device checks passed on 0.1.0-6. Automatic loading confirmed after enabling the setting, no fix necessary. See docs/testing/alpha2-reading-experience.md. Exact package checksum/validator output and security edge-case checks remain outstanding.

- 2026-12-14: RevMikeG reports all 20 localisation and regression checks passed on 0.1.0-7. See docs/testing/alpha2-localisation.md. English/German catalogues and independent news language reported working. Inline translation annotations, independent linguistic/visual review, exact package validation evidence and security edge-case tests remain outstanding.
