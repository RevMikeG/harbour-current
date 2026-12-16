# Current

Current is a native, privacy-focused news reader for Sailfish OS,
with optional on-device neural intelligence.

## Features

- Personalised For You edition
- International, national and regional news editions
- Hundreds of RSS and Atom news sources
- Preferred languages and publication filtering
- Custom news subscriptions
- OPML import and export
- Individual publication browsing
- Followed topics and publications
- Related-story grouping and full coverage
- Native article reader
- Optional publisher article retrieval
- Optional article photographs
- Saved articles and offline reading
- Feed health and refresh diagnostics
- Local interest learning
- Optional neural recommendations
- Optional semantic story grouping
- Native model downloading, verification and removal
- English and German interfaces
- Native Sailfish Silica controls and ambience support

## Local intelligence

Current uses the multilingual E5 Small language model for
optional semantic recommendations and related-story grouping.

Both features can be enabled independently.

The model can be downloaded from Settings → On-device
intelligence. The download is approximately 124 MB.

Model files are verified against pinned SHA256 checksums.
Inference takes place locally using ONNX Runtime and
SentencePiece.

No AI subscription, cloud inference service or AI API key
is required.

Current remains fully usable without the model, using
keyword-based recommendations and story grouping instead.

## Installation

Install the AArch64 RPM from the project releases when available.

The current beta targets Sailfish OS 5.1.0.11 on AArch64.
Other architectures and operating system versions have not
been validated.

## Building from source

See [BUILDING.md](BUILDING.md) for complete build instructions,
including native dependencies, package creation and validation.

## Privacy

Reading history, learned interests and neural embeddings are
processed and stored locally.

Network access is used for news feeds, optional wider news
discovery, publisher content and optional model downloads.

See [PRIVACY.md](PRIVACY.md) for further information.

## Known limitations

- Wider news discovery may fail on the first refresh following
  installation. Subsequent refreshes should work normally.
- Publisher feed availability and article content vary.
- Some publishers restrict access to full articles.
- Semantic story grouping does not establish factual accuracy.
- This is beta software requiring further independent testing.

## Licence

Copyright © 2026 Mike Green (RevMikeG).

Current is licensed under the GNU General Public License,
version 3 or, at your option, any later version.

SPDX-License-Identifier: GPL-3.0-or-later

See [LICENSE](LICENSE).

Third-party dependencies retain their respective licences.

News articles, photographs, publication names and other publisher
content remain subject to their respective rights.

## Acknowledgements

- Jolla and the Sailfish OS community
- ONNX Runtime contributors
- SentencePiece contributors
- The multilingual E5 research team
- Xenova for the ONNX model conversion
- News publishers providing RSS and Atom feeds

Development has included AI-assisted code generation.
Independent human review and testing are welcomed.
