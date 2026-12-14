import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var navigationStack
 id: page
 allowedOrientations: Orientation.All
 property var results: []
 SilicaListView {
 anchors.fill: parent
 model: page.results
 header: Column {
 width: parent.width
 PageHeader { title: 
 //% "Search news"
 qsTrId("current-search-news") }
 SearchField { id: query; width: parent.width; placeholderText: 
 //% "Search cached headlines"
 qsTrId("current-search-cached-headlines"); label: 
 //% "Search news"
 qsTrId("current-search-news"); EnterKey.onClicked: { debounce.stop(); page.results = news.search(text); focus = false }; onTextChanged: debounce.restart() }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: 
 //% "Follow this topic"
 qsTrId("current-follow-this-topic"); enabled: query.text.trim().length>0; onClicked: news.followTopic(query.text) }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: 
 //% "Search stays on this device."
 qsTrId("current-search-stays-on-this-device"); color: Theme.secondaryColor }
 }
 delegate: ListItem {
 id: searchRow
 width: ListView.view.width
 contentHeight: Math.max(Theme.itemSizeMedium, details.height+2*Theme.paddingLarge)
 onClicked: { var selected=modelData; navigationStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: selected, navigationStack: navigationStack }) }
 Column {
 id: details
 anchors.verticalCenter: parent.verticalCenter
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 Label { width: parent.width; text: modelData.title; color: searchRow.highlighted ? Theme.highlightColor : Theme.primaryColor; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { width: parent.width; visible: !!modelData.summary; text: modelData.summary || ""; textFormat: Text.PlainText; wrapMode: Text.Wrap; maximumLineCount: 3; elide: Text.ElideRight; font.pixelSize: Theme.fontSizeSmall; color: searchRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor }
 Label { width: parent.width; text: modelData.source + (modelData.published ? " · " + Qt.formatDateTime(new Date(Number(modelData.published)*1000), Qt.DefaultLocaleShortDate) : ""); color: searchRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 }
 }
 ViewPlaceholder { enabled: query.text.length>0 && !debounce.running && page.results.length===0; text: 
 //% "No matching cached stories"
 qsTrId("current-no-matching-cached-stories") }
 VerticalScrollDecorator {}
 }
 Timer { id: debounce; interval: 300; onTriggered: page.results=news.search(query.text) }
 Connections { target: news; onChanged: debounce.restart() }
}
