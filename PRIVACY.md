# Current privacy information

Current is designed to process news personalisation locally.

## Local data

Current stores information on the device, including:

- News subscriptions and preferences
- Cached headlines and article content
- Saved articles
- Reading history
- Followed topics and publications
- Learned interests
- Neural embeddings
- Optional language model files
- Feed refresh diagnostics

Neural headline processing runs locally.

Reading history and learned interests are not transmitted to
an AI inference service by Current.

## Network requests

Current connects to external services when retrieving:

- RSS and Atom feeds
- Wider news discovery through GDELT, when enabled
- Publisher article content, when requested
- Article photographs, when enabled
- Language model files, when requested

External services may receive IP addresses, request headers,
requested URLs and other normal connection metadata.

Current does not provide network anonymity.

Opening an article in an external browser is subject to that
browser's behaviour and the publisher's privacy policies.

## Language model

The optional multilingual E5 Small model is retrieved from
a pinned Hugging Face repository revision.

Downloaded files are checked against expected SHA256 hashes.

After installation, neural inference can operate offline.

No cloud AI inference service or AI API key is required.

## User controls

Users can independently enable or disable neural recommendations
and semantic story grouping.

The application provides controls to clear the photograph cache,
clear the intelligence cache, reset learned interests and
remove the downloaded model.

## Third-party content

News content and photographs are provided by external publishers
and remain subject to their respective rights and policies.

## Beta status

This information describes the intended application behaviour.
Independent security and privacy auditing remains outstanding.
