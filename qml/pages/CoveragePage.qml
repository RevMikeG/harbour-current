import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var reports: []
 SilicaListView {
 anchors.fill: parent
 header: PageHeader { title: qsTr("Full coverage") }
 model: reports
 delegate: ListItem {
 width: ListView.view.width
 contentHeight: details.height + Theme.paddingLarge
 onClicked: { var story=modelData; news.feedback(story.url,1); pageStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: story }) }
 Column {
 id: details
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 Label { width: parent.width; text: modelData.title; textFormat: Text.PlainText; wrapMode: Text.Wrap }
 Label { width: parent.width; text: modelData.source; color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 }
 }
 VerticalScrollDecorator {}
 }
}
