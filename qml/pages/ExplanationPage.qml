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
 PageHeader { title: qsTrId("current-why-this-story") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: story.title || ""; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: story.discovery ? qsTrId("current-selected-to-help-you-discover-something-new") : story.reasons && story.reasons.length ? qsTrId("current-matches-learned-headline-terms-1-these-are-used-in-your-personalised-edition").arg(story.reasons.join(", ")) : qsTrId("current-no-strong-matching-learned-terms-freshness-and-coverage-also-help-select-stories") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost > 0.05; text: qsTrId("current-local-semantic-matching-also-found-similarities-to-articles-you-previously-interacted-with") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost < -0.05; text: qsTrId("current-neural-negative-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost > 0.05 || story.semanticBoost < -0.05; text: qsTrId("current-neural-score-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticCoverageCount > 0; text: qsTrId("current-neural-coverage-explanation") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTrId("current-your-learned-interests-are-stored-on-this-device") }
 }
 }
}
