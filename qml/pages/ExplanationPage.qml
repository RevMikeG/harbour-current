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
 PageHeader { title: qsTr("Why this story?") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: story.title || ""; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: story.discovery ? qsTr("Selected to help you discover something new.") : story.reasons && story.reasons.length ? qsTr("Matches learned headline terms: %1. These are used in your personalised edition.").arg(story.reasons.join(", ")) : qsTr("No strong matching learned terms. Freshness and coverage also help select stories.") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; visible: story.semanticBoost > 0.05; text: qsTr("Local semantic matching also found similarities to articles you previously interacted with.") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTr("Your learned interests are stored on this device.") }
 }
 }
}
