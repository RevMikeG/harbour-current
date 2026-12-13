import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 allowedOrientations: Orientation.All
 property var results: []
 SilicaListView {
 anchors.fill: parent
 model: page.results
 header: Column {
 width: parent.width
 PageHeader { title: qsTr("Search news") }
 SearchField { id: query; width: parent.width; placeholderText: qsTr("Search cached headlines"); onTextChanged: debounce.restart() }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Follow this topic"); enabled: query.text.trim().length>0; onClicked: news.followTopic(query.text) }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTr("Search stays on this device."); color: Theme.secondaryColor }
 }
 delegate: ListItem {
 width: ListView.view.width
 contentHeight: details.height+Theme.paddingLarge
 onClicked: { var story=modelData; news.feedback(story.url,1); pageStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: story }) }
 Column {
 id: details
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 Label { width: parent.width; text: modelData.title; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { width: parent.width; text: modelData.source; color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall; textFormat: Text.PlainText }
 }
 }
 ViewPlaceholder { enabled: query.text.length>0 && !debounce.running && page.results.length===0; text: qsTr("No matching cached stories") }
 VerticalScrollDecorator {}
 }
 Timer { id: debounce; interval: 300; onTriggered: page.results=news.search(query.text) }
 Connections { target: news; onChanged: debounce.restart() }
}
