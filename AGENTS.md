# Current development rules

Use [moWerk's SailfishOS AGENTS.md](https://github.com/moWerk/sailfish-rag/blob/main/SailfishOS/AGENTS.md) as the upstream development and review reference, including its linked design corpus. Credit moWerk, Jolla and the contributors identified there. This is a project-specific companion, not a verbatim copy.

## Local setup
- Author: RevMikeG; Current, native privacy-first news.
- Target: SailfishOS 5.1.0.11 AArch64, Qt 5.6.3 compatibility.
- Device: author-operated Jolla; no autonomous device access granted. Never assume access to a daily phone.
- Build: Sailfish SDK on author's development machine; no private paths or host names in repository documentation.
- Store intent: Harbour-compatible development; publication requires author approval.
- Findings: docs/findings.md; state: docs/state.md.

## Requirements
- Native Silica, Theme values, page stack gestures, useful cover, at most four pulley actions, long-press item actions, adequate touch targets and scroll decorators, empty states, keyboard actions, remorse confirmation for destructive actions.
- Preserve author-approved visual design and launcher artwork. Propose significant redesigns and obtain approval; rendered device verification is required before visual claims.
- Check Qt 5.6 APIs, Harbour dependencies, minimal Sailjail permissions, and translation IDs/catalogues. Do not claim compliance based on package validation alone.
- Separate confirmed source observations, reported device results, inferred findings and unverified work. Record checked and unchecked items per change. Keep commits coherent and reviewable; no history rewrite of pushed changes.
- Use qmllint-qt5 where available, source tests, SDK build, Harbour checks and installed-device QML logs (QT_LOGGING_TO_CONSOLE=1). Do not mistake an unavailable tool for a passing check.
- AI-generated source remains a prototype pending competent review. Public releases are prereleases until review; disclose contribution honestly. No upstream publication without author approval.
