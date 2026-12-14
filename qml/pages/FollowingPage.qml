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
 PageHeader { title: qsTrId("current-following") }
 TextField { id: topic; width: parent.width; placeholderText: qsTrId("current-topic-or-phrase"); label: qsTrId("current-follow-a-topic"); EnterKey.enabled: text.trim().length > 0; EnterKey.onClicked: { news.followTopic(text); text="" } }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-follow"); enabled: topic.text.trim().length>0; onClicked: { news.followTopic(topic.text); topic.text="" } }
 SectionHeader { text: qsTrId("current-topics") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: news.topics.length===0; color: Theme.secondaryHighlightColor; text: qsTrId("current-no-followed-topics"); wrapMode: Text.Wrap }
 Repeater { model: news.topics; delegate: ListItem { width: body.width; contentHeight: Theme.itemSizeMedium; Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; anchors.verticalCenter: parent.verticalCenter; text: modelData; truncationMode: TruncationMode.Fade; textFormat: Text.PlainText } menu: ContextMenu { MenuItem { text: qsTrId("current-unfollow"); onClicked: news.unfollowTopic(modelData) } } } }
 SectionHeader { text: qsTrId("current-publications") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: news.followedSources.length===0; color: Theme.secondaryHighlightColor; text: qsTrId("current-no-followed-publications"); wrapMode: Text.Wrap }
 Repeater { model: news.followedSources; delegate: ListItem { width: body.width; contentHeight: Theme.itemSizeMedium; Label { x: Theme.horizontalPageMargin; anchors.verticalCenter: parent.verticalCenter; text: modelData; textFormat: Text.PlainText } menu: ContextMenu { MenuItem { text: qsTrId("current-unfollow"); onClicked: news.followSource(modelData,false) } } } }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; color: Theme.secondaryColor; text: qsTrId("current-follow-publications-from-a-story-s-context-menu-matching-stories-appear-in-the-following-edition") }
 }
 VerticalScrollDecorator {}
 }
}
