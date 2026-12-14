import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: body.height + Theme.paddingLarge
 Column {
 id: body
 width: parent.width
 PageHeader { title: qsTr("Following") }
 TextField { id: topic; width: parent.width; placeholderText: qsTr("Topic or phrase"); label: qsTr("Follow a topic"); EnterKey.enabled: text.trim().length > 0; EnterKey.onClicked: { news.followTopic(text); text="" } }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Follow"); enabled: topic.text.trim().length>0; onClicked: { news.followTopic(topic.text); topic.text="" } }
 SectionHeader { text: qsTr("Topics") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: news.topics.length===0; color: Theme.secondaryHighlightColor; text: qsTr("No followed topics"); wrapMode: Text.Wrap }
 Repeater { model: news.topics; delegate: ListItem { width: body.width; contentHeight: Theme.itemSizeMedium; Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; anchors.verticalCenter: parent.verticalCenter; text: modelData; truncationMode: TruncationMode.Fade; textFormat: Text.PlainText } menu: ContextMenu { MenuItem { text: qsTr("Unfollow"); onClicked: news.unfollowTopic(modelData) } } } }
 SectionHeader { text: qsTr("Publications") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: news.followedSources.length===0; color: Theme.secondaryHighlightColor; text: qsTr("No followed publications"); wrapMode: Text.Wrap }
 Repeater { model: news.followedSources; delegate: ListItem { width: body.width; contentHeight: Theme.itemSizeMedium; Label { x: Theme.horizontalPageMargin; anchors.verticalCenter: parent.verticalCenter; text: modelData; textFormat: Text.PlainText } menu: ContextMenu { MenuItem { text: qsTr("Unfollow"); onClicked: news.followSource(modelData,false) } } } }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; color: Theme.secondaryColor; text: qsTr("Follow publications from a story’s context menu. Matching stories appear in the Following edition.") }
 }
 VerticalScrollDecorator {}
 }
}
