# Current development state

2026-12-14

- Reported: RevMikeG tested 0.1.0-1 on a Jolla, 21/21 checks passed; see testing/alpha1.md. Harbour passed; RPMLint outstanding findings documented there.
- Confirmed by source inspection: 0.1.0-2 introduces local feed content reader, and Silica refinements following moWerk's guidance. Not built or rendered on device yet.
- Pending: SDK build and Harbour validation, runtime QML log check, portrait/landscape and ambience verification, reader offline and database upgrade tests, translation IDs/catalogues, native sharing, secure redirects, publisher-page extraction, neural runtime packaging and parity.
- No device or SDK shell access through the repository connector. Author performs device and SDK checks.

- Reported: 0.1.0-2 installed; article tap failed with `ReferenceError: pageStack is not defined`. 0.1.0-3 source fix pending SDK and device validation. No claim of successful reader navigation yet.

- 2026-12-14: RevMikeG reports 12/12 navigation regression checks passed on 0.1.0-3, including no pageStack errors in runtime logs. See docs/testing/alpha2-navigation.md. Other verification gates remain open.

- 0.1.0-4: source implements explicitly requested publisher text download, same-host HTTPS redirects (up to three), conservative article/main paragraph extraction and separate cache. No automatic download or cookie use. Build, fixture tests and device verification pending. Feed redirect handling remains unchanged.

- 2026-12-14: RevMikeG reports all 14 publisher-reader device checks passed on 0.1.0-4. See docs/testing/alpha2-publisher-reader.md. Offline cache and BBC/Guardian extraction now reported working; security edge-case fixtures and exact package validation evidence remain outstanding.

- 0.1.0-5: list summaries and publication dates added in source; image support pending. SDK and device checks outstanding.

- 0.1.0-5 image backend and QML committed: opt-in JPEG/PNG retrieval from feed metadata, JPEG disk cache (32 MiB/250 files), no redirects. Runtime, cache bounds, image decoding, layout and privacy edge-case tests outstanding. Refresh feeds to populate metadata for existing stories.

- 2026-12-14: RevMikeG reports 18/18 photograph and presentation device checks passed on 0.1.0-5, including offline images, settings persistence, both orientations, ambience and reader regression. See docs/testing/alpha2-photographs.md. Cache eviction, malformed image and network edge-case fixtures, exact package validation evidence and independent screenshot review remain outstanding.

- 0.1.0-6 source adds opt-in automatic publisher retrieval, persistent reading size, relative times on main news list and read filtering (saved items exempt). SDK and device tests pending. Sharing, cache clearing, and publisher photo discovery deferred.

- 0.1.0-6 adds Sailfish.Share 1.0 ShareAction (link payload, clipboard fallback retained), confirmed cache deletion action that disables image downloads to avoid immediate refill, and adaptive image sizing. API reference: https://sailfishos.org/develop/docs/declarative-transferengine/qml-sailfishshare-sailfish-share-shareaction.html/ and https://docs.sailfishos.org/Develop/Apps/Harbour/Allowed_APIs/. No new permissions. Publisher-page photo discovery deferred. SDK/device and share target compatibility not checked.

- 2026-12-14: RevMikeG reports all 27 reading-experience device checks passed on 0.1.0-6. Automatic loading confirmed after enabling the setting, no fix necessary. See docs/testing/alpha2-reading-experience.md. Exact package checksum/validator output and security edge-case checks remain outstanding.

- 0.1.0-7: 108 English/German translation IDs, system-language selection at startup and English fallback catalogue. News edition settings independent. Catalogue compilation, SDK dependency naming and rendered translations not yet checked. Source annotations and translation coverage audit pending.

- 2026-12-14: RevMikeG reports all 20 localisation and regression checks passed on 0.1.0-7. See docs/testing/alpha2-localisation.md. English/German catalogues and independent news language reported working. Inline translation annotations, independent linguistic/visual review, exact package validation evidence and security edge-case tests remain outstanding.

- 0.1.0-8 work in progress: conservative same-host HTTPS feed redirects, inline translation annotations, translation and redirect fixtures, bounded image decoding and cache eviction helpers, opt-in publisher Open Graph discovery and image fixtures. Tests not executed; SDK, visual audit, fresh-install instructions and beta regression remain pending.

- 0.1.0-8 candidate source review: corrected automatic semicolon insertion after return in relative time function; improved metadata wrapping, followed-item spacing, and cover bindings. README now documents fresh build and host fixtures. RPM release incremented to 8. No independent build, runtime profile, visual review or fixture execution yet. Public release not authorised.

- 0.1.0-8 rejected: user reports feed retrieval and page-loading failures. Runtime screenshot confirms duplicate textFormat assignment in ArticlePage.qml:65:228. Feed failure cause unconfirmed. Recovery 0.1.0-9 restores 0.1.0-7 runtime sources and build configuration; experimental test fixtures retained outside build. SDK and device recovery pending. Do not publish 0.1.0-8.

- 0.1.0-10: user reports approximately ten-second unresponsive warning during refresh. Source review found per-statement SQLite autocommit and full model notification after each reply. Batch RSS/Atom writes per feed, suppress intermediate changed notifications, hoist per-article settings reads, add timing logs. No QML or network policy changes. Device performance and recovery not yet confirmed; further ranking optimisation or worker-thread processing may be needed.

- 0.1.0-10: author reports refresh performance recovery works perfectly. Exact device timings and checksum not supplied.
- 0.1.1-1: source directory architecture, 22 existing sources classified, optional source settings, native search/category/enabled filters and four concurrent RSS requests. No new feed endpoints in this build. SDK/device testing pending; European catalog expansion, conditional HTTP and backoff remain future work.

- 0.1.1-1 device diagnostic: SearchPage.qml:14:234 unexpected semicolon after EnterKey handler. Feed processing 0–78 ms, personalised model rebuild 136–150 ms for 664 rows in supplied screenshot. 0.1.1-2 removes the invalid separator; no backend or other QML changes. Device retest pending. Other checklist items not yet confirmed.

- 0.1.1-2: author confirms main Search page loads; remaining checklist not explicitly confirmed.
- 0.1.2-1: add 24 opt-in European feed endpoints from published listings and publisher documentation (France, Germany, Spain, Italy, Netherlands, Poland, Greece, Sweden, Iceland, Romania, Croatia, Belgium). Live endpoint retrieval, SDK and device checks pending. No change to networking, QML or default activation. Further European countries and specialist categories pending.

- 2026-12-14: maintainer reports all works for 0.1.2-1 following the 17-item checklist. See docs/testing/european-news-0.1.2-1.md. Preserve this baseline; individual feed availability and package checksum/validator evidence not independently confirmed.

- 0.1.2-2: 20 additional optional feeds, 66 total, 26 country codes including US. Added country filter, translated country names and country-name search. Existing network implementation unchanged. Source references: https://www.rtp.pt/noticias/rss/feeds, https://yle.fi/rss, https://feeder.co/knowledge-base/rss-content/rss-lists-popular-and-useful-rss-feeds/, https://github.com/koala73/worldmonitor/blob/main/src/config/feeds.ts, https://opencode.terrychan.org/plenaryapp/awesome-rss-feeds, https://checkrss.com/rss-feeds/news/page/2/, https://feeder.co/uk/discover/91be5f4099/civil-ge. Live retrieval, SDK build and device testing pending. Remaining countries not yet covered include Austria, Switzerland, Lithuania, Czechia, Slovakia, Hungary, Moldova, Bulgaria, remaining Balkans, microstates, Turkey, Armenia and Azerbaijan; no claim of full European coverage.

- 2026-12-14: maintainer explicitly reports 21/21 PASS on 0.1.2-2, including translated country selector, combined filters, multilingual reading and responsive refresh. See docs/testing/european-news-0.1.2-2.md. Preserve this baseline; per-endpoint verification and exact package checksum/validator evidence remain outstanding.

- 0.1.2-3: 13 additional documented feed addresses, 79 total, 37 country codes including US. 11 new translated country filter entries. References: https://rss.orf.at/?file=news.xml, https://feeder.co/discover/b1cab9ccdb/srf-ch-news-bnf-rss-1890, https://www.idnes.cz/rss, https://operator.gnk-asg.hr/en/mreza/izvori/, https://checkrss.com/lrt-rss-feed/, https://feeder.co/discover/7e49365acf/rs-n1info-com, https://feeder.co/ca/discover/cbf01c4704/bondia-ad, https://feeder.co/discover/site/vaticannews.va, https://feeder.co/discover/8001d9a2e6/en-trend-az, https://clawhub.ai/yalcindemir/skills/turkey-news. No live device endpoint checks or SDK build yet. Remaining geographical gaps include Slovakia, Luxembourg, Belarus, Moldova, Bulgaria, Albania, Bosnia and Herzegovina, Kosovo, Montenegro, North Macedonia, Armenia, Monaco, San Marino and Liechtenstein. No network engine changes.

- 2026-12-14: maintainer explicitly reports 17/17 PASS on 0.1.2-3. All 11 additional countries appear; 79 feeds, translated selector, multilingual reader and responsive refresh confirmed by maintainer. See docs/testing/european-news-0.1.2-3.md. Preserve this baseline; individual endpoint and exact package verification remain outstanding.

- 0.1.2-4: 11 additional opt-in feed addresses, 90 total, 47 country codes including US. Ten additional translated country entries. Sources: https://today.rtl.lu/rss, https://www.monaco-tribune.com/flux-rss-sur-monaco-tribune/, https://www.rferl.org/rssfeeds, https://github.com/koala73/worldmonitor/blob/main/src/config/feeds.ts. RFE/RL entries are international country coverage, not domestic newspapers. Direct feed retrieval could not be verified in research tool. Slovakia, Albania, San Marino and Liechtenstein remain geographical gaps; Slovakia TASR and Luxembourg RTL publication terms require review before public distribution. SDK/device tests and public distribution rights review pending. No changes to network engine.

- 2026-12-14: maintainer explicitly reports 17/17 PASS on 0.1.2-4, including 90 feeds, ten additional countries, domestic and RFE/RL retrieval, translated filters and responsive refresh. See docs/testing/european-news-0.1.2-4.md. Preserve this baseline. Per-endpoint verification, exact package evidence and publisher usage terms review remain outstanding.

- 0.1.2-5: four optional general news feed candidates, 94 total, 51 country codes including US. Final four translated country entries: Slovakia, Albania, San Marino, Liechtenstein. Sources: https://feeder.co/discover/3c54473774/sme-sk-rss-title ; https://www.arcadiagames.net/sq/knowledge-base/rss-basics/is-rss-dead/ ; https://insider.sm/notizie/notizie-san-marino/ (publisher RSS link); https://rssamp.com/lie-zeit-li (source feed link). Direct live retrieval not confirmed; web research could not open the San Marino and Liechtenstein XML endpoints. All 50 countries in chosen European scope represented in catalogue, not a claim that all feeds work. No network-engine changes. SDK/device testing and publisher rights review pending.

- 2026-12-14: 0.1.2-5 maintainer reports 18/18 PASS, explicitly including all four new feed endpoints. See docs/testing/european-news-0.1.2-5.md. Next priority: broaden mainstream newspaper coverage in UK and major European Sailfish markets before technology. Individual verification of all existing endpoints and publisher rights review remain pending.

- 0.1.2-6: combined mainstream newspaper expansion, 60 new opt-in feeds, 154 total. Published feed listings used include https://hushread.com/blog/uk-news-rss-feeds, https://docs.loop24.no/loopsign/rss-feeds/, https://juoruankka.com/, https://github.com/Kronaxis/dynamics-8/blob/main/DATA_SOURCES_NL_BE.md, https://ma-ligne-de-vie.fr/sante-sources, https://www.corriere.it/rss/, https://operator.gnk-asg.hr/en/mreza/izvori/, and Feeder publication directories. No engine/UI changes. Not every originally proposed newspaper included: unresolved/stale endpoints and further Swiss/Polish coverage remain. Device retrieval and publisher usage rights pending; no public release authorised.

- 2026-12-14: maintainer explicitly reports 22/22 PASS on 0.1.2-6, including 154 feeds, major UK newspapers, German and Finnish papers, other European publications, filters, reader and responsive refresh. See docs/testing/european-news-0.1.2-6.md. Preserve this baseline. Individual endpoint verification, exact package evidence and publisher usage rights review remain outstanding. Next: combined technology collection.

- 0.1.3-1: 71 new optional technology feeds, 225 total. Jolla Blog is now a forum category (31), with separate Sailfish community news (25), announcements (17) and latest topics feeds. All new entries use existing country codes. No runtime/UI changes. Reference directories: https://checkrss.com/rss-feeds/technology/, https://oatmeal.zordonintelligence.pl/en/feeds/tech/, https://news.rs1.es/about.html, https://forum.sailfishos.org/c/blog/31, https://forum.sailfishos.org/c/community-news/25, https://forum.sailfishos.org/c/announcements/17, https://bbs.io-tech.fi/threads/rss-lukijaa-io-techin-uutiset-techbbs-aan.90917/. Some candidate addresses inferred from conventional RSS paths; not individually live-tested. International English-language sources assigned approximate editorial/publisher country; further national coverage and metadata review pending. SDK/device and rights review pending; no publication authorised.

- Planned 0.1.7 (maintainer request, 2026-12-14): add distinct Politics, Education, Academia and Church categories, translated English/German labels and optional RSS/Atom collections. Include UK and European parliamentary/institutional and diverse editorial political sources, education journalism and institutions, academic research/news, Anglican/diocesan/ecumenical and other denominational church news. Verify feed endpoints and publisher terms; preserve user preferences and refresh concurrency. This is a roadmap addition only, not implementation or public release.

- 2026-12-14: maintainer explicitly reports 25/25 PASS on 0.1.3-1, including 225 feeds, all four Jolla/Sailfish sources, selected Linux and national technology feeds, combined filters, native reading, existing newspaper regression and responsive refresh. See docs/testing/technology-0.1.3-1.md. Preserve this baseline. Individual endpoint verification, exact package evidence and publisher usage rights review remain outstanding. Next: combined European sports collection; retain planned 0.1.7 Politics, Education, Academia and Church milestone.
