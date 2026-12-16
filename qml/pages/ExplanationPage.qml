import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 property var story: ({})
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: body.height + Theme.paddingLarge
 VerticalScrollDecorator {}
 Column {
 id: body
 width: parent.width
 spacing: Theme.paddingLarge
 PageHeader { title:
//% "Why this story?"
qsTrId("current-why-this-story") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: story.title || ""; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: story.discovery ?
//% "Selected to help you discover something new."
qsTrId("current-selected-to-help-you-discover-something-new") : story.reasons && story.reasons.length ?
//% "Matches learned headline terms: %1. These are used in your personalised edition."
qsTrId("current-matches-learned-headline-terms-1-these-are-used-in-your-personalised-edition").arg(story.reasons.join(", ")) :
//% "No strong matching learned terms. Freshness and coverage also help select stories."
qsTrId("current-no-strong-matching-learned-terms-freshness-and-coverage-also-help-select-stories") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost > 0.05; text:
//% "Local semantic matching also found similarities to articles you previously interacted with."
qsTrId("current-local-semantic-matching-also-found-similarities-to-articles-you-previously-interacted-with") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost < -0.05; text:
//% "Local semantic matching reduced this story’s ranking because of earlier feedback."
qsTrId("current-neural-negative-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost > 0.05 || story.semanticBoost < -0.05; text:
//% "Semantic matching is one factor alongside freshness, keyword preferences and publication diversity. It does not determine whether a report is true."
qsTrId("current-neural-score-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticCoverageCount > 0; text:
//% "Local semantic matching helped group reports in this story. Related reports may still describe different developments."
qsTrId("current-neural-coverage-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
//% "Your learned interests are stored on this device."
qsTrId("current-your-learned-interests-are-stored-on-this-device") }
 }
 }
}
