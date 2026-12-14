import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var navigationStack
 allowedOrientations: Orientation.All
 property var reports: []
 SilicaListView {
 anchors.fill: parent
 header: PageHeader { title: 
 //% "Full coverage"
 qsTrId("current-full-coverage") }
 model: reports
 delegate: ListItem {
 id: coverageRow
 width: ListView.view.width
 contentHeight: Math.max(Theme.itemSizeMedium, details.height + 2*Theme.paddingLarge)
 onClicked: { var selected=modelData; navigationStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: selected, navigationStack: navigationStack }) }
 Column {
 id: details
 anchors.verticalCenter: parent.verticalCenter
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 Label { width: parent.width; text: modelData.title; color: coverageRow.highlighted ? Theme.highlightColor : Theme.primaryColor; textFormat: Text.PlainText; wrapMode: Text.Wrap }
 Label { width: parent.width; visible: !!modelData.summary; text: modelData.summary || ""; textFormat: Text.PlainText; wrapMode: Text.Wrap; maximumLineCount: 3; elide: Text.ElideRight; font.pixelSize: Theme.fontSizeSmall; color: coverageRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor }
 Label { width: parent.width; text: modelData.source + (modelData.published ? " · " + Qt.formatDateTime(new Date(Number(modelData.published)*1000), Qt.DefaultLocaleShortDate) : ""); textFormat: Text.PlainText; color: coverageRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 }
 }
 ViewPlaceholder { enabled: reports.length === 0; text: 
 //% "No other reports"
 qsTrId("current-no-other-reports") }
 VerticalScrollDecorator {}
 }
}
