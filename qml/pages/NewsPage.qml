import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.articles
 header: Column {
 width: parent.width
 PageHeader { title: qsTr("Current") }
 ComboBox {
 width: parent.width
 label: qsTr("Edition")
 menu: ContextMenu {
 MenuItem { text: qsTr("For you"); onClicked: news.selectMode("personal") }
 MenuItem { text: qsTr("Headlines"); onClicked: news.selectMode("headlines") }
 MenuItem { text: qsTr("Local"); onClicked: news.selectMode("local") }
 MenuItem { text: qsTr("Following"); onClicked: news.selectMode("following") }
 MenuItem { text: qsTr("Saved"); onClicked: news.selectMode("saved") }
 }
 }
 Label { x: Theme.horizontalPageMargin; text: news.status; color: Theme.secondaryColor }
 }
 PullDownMenu {
 MenuItem { text: qsTr("Settings"); onClicked: pageStack.push(settingsPage) }
 MenuItem { text: qsTr("Search"); onClicked: pageStack.push(Qt.resolvedUrl("SearchPage.qml")) }
 MenuItem { text: qsTr("Manage following"); onClicked: pageStack.push(Qt.resolvedUrl("FollowingPage.qml")) }
 MenuItem { text: qsTr("Refresh"); onClicked: news.refresh() }
 }
 delegate: ListItem {
 width: ListView.view.width
 contentHeight: article.height + Theme.paddingLarge
 onClicked: { var story=modelData; news.feedback(story.url,1); pageStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: story }) }
 Column {
 id: article
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 spacing: Theme.paddingSmall
 Label { width: parent.width; text: modelData.title; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { width: parent.width; text: modelData.source; color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 Label { width: parent.width; visible: modelData.publisherCount > 1; text: qsTr("Full coverage · %1 publishers").arg(modelData.publisherCount); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeSmall }
 }
 menu: ContextMenu {
 MenuItem { visible: modelData.coverage && modelData.coverage.length > 1; text: qsTr("Full coverage"); onClicked: pageStack.push(Qt.resolvedUrl("CoveragePage.qml"), { reports: modelData.coverage }) }
 MenuItem { text: news.followedSources.indexOf(modelData.publisher)>=0 ? qsTr("Unfollow publication") : qsTr("Follow publication"); onClicked: news.followSource(modelData.publisher,news.followedSources.indexOf(modelData.publisher)<0) }
 MenuItem { text: qsTr("Why this story?"); onClicked: pageStack.push(Qt.resolvedUrl("ExplanationPage.qml"), { story: modelData }) }
 MenuItem { text: qsTr("More like this"); onClicked: news.feedback(modelData.url,6) }
 MenuItem { text: qsTr("Less like this"); onClicked: news.feedback(modelData.url,-6) }
 MenuItem { text: modelData.saved ? qsTr("Remove saved article") : qsTr("Save article"); onClicked: news.save(modelData.url) }
 }
 }
 ViewPlaceholder { enabled: !news.busy && news.articles.length===0; text: qsTr("No articles"); hintText: qsTr("Pull down to refresh") }
 VerticalScrollDecorator {}
 }
 Component {
 id: settingsPage
 Page {
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: settingsColumn.height
 Column {
 id: settingsColumn
 width: parent.width
 PageHeader { title: qsTr("Settings") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Manage interests"); onClicked: pageStack.push(Qt.resolvedUrl("InterestsPage.qml")) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Reset learned interests"); onClicked: news.resetLearning() }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("News sources and edition"); onClicked: pageStack.push(Qt.resolvedUrl("SourcesPage.qml")) }
 SectionHeader { text: qsTr("About") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTr("Current 0.1.0 Alpha 2 — local news personalisation prototype.") }
 }
 }
 }
 }
 Component.onCompleted: news.refresh()
}
