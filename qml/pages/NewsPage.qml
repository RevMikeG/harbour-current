import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var navigationStack
 id: page
 property double clockNow: Date.now()
 Timer { interval: 60000; running: page.status === PageStatus.Active; repeat: true; onTriggered: page.clockNow = Date.now() }
 function publicationAge(timestamp) {
     var seconds = Math.max(0, Math.floor(clockNow/1000 - Number(timestamp)))
     if (seconds < 60) return qsTr("Just now")
     if (seconds < 3600) return qsTr("%n minute(s) ago", "", Math.floor(seconds/60))
     if (seconds < 86400) return qsTr("%n hour(s) ago", "", Math.floor(seconds/3600))
     if (seconds < 604800) return qsTr("%n day(s) ago", "", Math.floor(seconds/86400))
     return Qt.formatDateTime(new Date(Number(timestamp)*1000), Qt.DefaultLocaleShortDate)
 }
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
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: news.status; color: Theme.secondaryHighlightColor }
 }
 PullDownMenu {
 MenuItem { text: qsTr("Settings"); onClicked: navigationStack.push(settingsPage) }
 MenuItem { text: qsTr("Search"); onClicked: navigationStack.push(Qt.resolvedUrl("SearchPage.qml"), { navigationStack: navigationStack }) }
 MenuItem { text: qsTr("Manage following"); onClicked: navigationStack.push(Qt.resolvedUrl("FollowingPage.qml")) }
 MenuItem { text: qsTr("Refresh"); enabled: !news.busy; onClicked: news.refresh() }
 }
 delegate: ListItem {
 id: newsRow
 width: ListView.view.width
 contentHeight: Math.max(Theme.itemSizeMedium, article.height + 2*Theme.paddingLarge)
 onClicked: { var selected=modelData; navigationStack.push(Qt.resolvedUrl("ArticlePage.qml"), { story: selected, navigationStack: navigationStack }) }
 Column {
 id: article
 anchors.verticalCenter: parent.verticalCenter
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 spacing: Theme.paddingSmall
 Image {
 id: thumbnail
 property string articleUrl: modelData.url || ""
 function updateImage() {
     source = news.imagesEnabled ? news.cachedImage(articleUrl) : ""
     if(news.imagesEnabled && articleUrl && !source.toString()) news.requestImage(articleUrl)
 }
 Component.onCompleted: updateImage()
 onArticleUrlChanged: updateImage()
 Connections {
     target: news
     onImageAvailable: { if(article === thumbnail.articleUrl) thumbnail.updateImage() }
     onImagePreferenceChanged: thumbnail.updateImage()
     onImageRequestFinished: { if(!thumbnail.source.toString()) thumbnail.updateImage() }
     onChanged: { if(!thumbnail.source.toString()) thumbnail.updateImage() }
 }
 visible: status === Image.Ready && news.imagesEnabled
 width: parent.width
 height: visible ? Math.min(width * 0.5, Theme.itemSizeExtraLarge * 2) : 0
 fillMode: Image.PreserveAspectCrop
 cache: false
 asynchronous: true
 }
 Label { width: parent.width; text: modelData.title; color: newsRow.highlighted ? Theme.highlightColor : modelData.read ? Theme.secondaryColor : Theme.primaryColor; wrapMode: Text.Wrap; textFormat: Text.PlainText }
 Label { width: parent.width; visible: !!modelData.summary; text: modelData.summary || ""; textFormat: Text.PlainText; wrapMode: Text.Wrap; maximumLineCount: 3; elide: Text.ElideRight; font.pixelSize: Theme.fontSizeSmall; color: newsRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor }
 Label { width: parent.width; text: (modelData.read ? qsTr("Read") + " · " : "") + modelData.source + (modelData.published ? " · " + page.publicationAge(modelData.published) : ""); textFormat: Text.PlainText; color: newsRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 Label { width: parent.width; visible: modelData.publisherCount > 1; text: qsTr("Full coverage · %1 publishers").arg(modelData.publisherCount); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeSmall }
 }
 menu: ContextMenu {
 MenuItem { visible: modelData.coverage && modelData.coverage.length > 1; text: qsTr("Full coverage"); onClicked: navigationStack.push(Qt.resolvedUrl("CoveragePage.qml"), { reports: modelData.coverage, navigationStack: navigationStack }) }
 MenuItem { text: news.followedSources.indexOf(modelData.publisher)>=0 ? qsTr("Unfollow publication") : qsTr("Follow publication"); onClicked: news.followSource(modelData.publisher,news.followedSources.indexOf(modelData.publisher)<0) }
 MenuItem { text: qsTr("Why this story?"); onClicked: navigationStack.push(Qt.resolvedUrl("ExplanationPage.qml"), { story: modelData }) }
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
 allowedOrientations: Orientation.All
 RemorsePopup { id: resetRemorse }
 RemorsePopup { id: cacheRemorse }
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: settingsColumn.height + Theme.paddingLarge
 VerticalScrollDecorator {}
 Column {
 id: settingsColumn
 width: parent.width
 spacing: Theme.paddingMedium
 PageHeader { title: qsTr("Settings") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Manage interests"); onClicked: navigationStack.push(Qt.resolvedUrl("InterestsPage.qml")) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Reset learned interests"); onClicked: resetRemorse.execute(qsTr("Reset learned interests"), function() { news.resetLearning() }) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("News sources and edition"); onClicked: navigationStack.push(Qt.resolvedUrl("SourcesPage.qml")) }
 TextSwitch { width: parent.width; text: qsTr("Download article photographs"); description: qsTr("Images may use mobile data. Off by default."); checked: news.imagesEnabled; automaticCheck: false; onClicked: news.setImagesEnabled(!news.imagesEnabled) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Clear photograph cache"); onClicked: cacheRemorse.execute(qsTr("Clear photographs and disable downloads"), function() { news.clearImageCache() }) }
 SectionHeader { text: qsTr("Reading") }
 TextSwitch { width: parent.width; text: qsTr("Automatically load publisher articles"); description: qsTr("Connect to the publisher when opening an article. Off by default."); checked: news.autoLoadArticles; automaticCheck: false; onClicked: news.setAutoLoadArticles(!news.autoLoadArticles) }
 TextSwitch { width: parent.width; text: qsTr("Hide read articles"); description: qsTr("Saved articles remain visible."); checked: news.hideRead; automaticCheck: false; onClicked: news.setHideRead(!news.hideRead) }
 SectionHeader { text: qsTr("About") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTr("Current 0.1.0 Alpha 2 — local news personalisation prototype.") }
 }
 }
 }
 }
 Component.onCompleted: news.refresh()
}
