import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var navigationStack
 id: page
 property double clockNow: Date.now()
 onStatusChanged: { if(status === PageStatus.Active) clockNow = Date.now() }
 Timer { interval: 60000; running: page.status === PageStatus.Active; repeat: true; onTriggered: page.clockNow = Date.now() }
 function publicationAge(timestamp) {
     var seconds = Math.max(0, Math.floor(clockNow/1000 - Number(timestamp)))
     if (seconds < 60) {
 return (
 //% "Just now"
 qsTrId("current-just-now")
 )
 }
     if (seconds < 3600) {
 return (
 //% "%n minute(s) ago"
 qsTrId("current-n-minute-s-ago", Math.floor(seconds/60))
 )
 }
     if (seconds < 86400) {
 return (
 //% "%n hour(s) ago"
 qsTrId("current-n-hour-s-ago", Math.floor(seconds/3600))
 )
 }
     if (seconds < 604800) {
 return (
 //% "%n day(s) ago"
 qsTrId("current-n-day-s-ago", Math.floor(seconds/86400))
 )
 }
     return Qt.formatDateTime(new Date(Number(timestamp)*1000), Qt.DefaultLocaleShortDate)
 }
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 id: newsList
 model: news.articles
 header: Column {
 width: parent.width
 PageHeader { title: 
 //% "Current"
 qsTrId("current-current") }
 ComboBox {
 width: parent.width
 label: 
 //% "Edition"
 qsTrId("current-edition")
 menu: ContextMenu {
 MenuItem { text: 
 //% "For you"
 qsTrId("current-for-you"); onClicked: news.selectMode("personal") }
 MenuItem { text: 
 //% "Headlines"
 qsTrId("current-headlines"); onClicked: news.selectMode("headlines") }
 MenuItem { text: 
 //% "Local"
 qsTrId("current-local"); onClicked: news.selectMode("local") }
 MenuItem { text: 
 //% "Following"
 qsTrId("current-following"); onClicked: news.selectMode("following") }
 MenuItem { text: 
 //% "Saved"
 qsTrId("current-saved"); onClicked: news.selectMode("saved") }
 }
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: news.status; color: Theme.secondaryHighlightColor }
 }
 PullDownMenu {
 MenuItem { text: 
 //% "Settings"
 qsTrId("current-settings"); onClicked: navigationStack.push(settingsPage) }
 MenuItem { text: 
 //% "Search"
 qsTrId("current-search"); onClicked: navigationStack.push(Qt.resolvedUrl("SearchPage.qml"), { navigationStack: navigationStack }) }
 MenuItem { text: 
 //% "Manage following"
 qsTrId("current-manage-following"); onClicked: navigationStack.push(Qt.resolvedUrl("FollowingPage.qml")) }
 MenuItem { text: 
 //% "Refresh"
 qsTrId("current-refresh"); enabled: !news.busy; onClicked: news.refresh() }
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
 Label { width: parent.width; text: (modelData.read ? 
 //% "Read"
 qsTrId("current-read") + " · " : "") + modelData.source + (modelData.published ? " · " + page.publicationAge(modelData.published) : ""); textFormat: Text.PlainText; wrapMode: Text.Wrap; color: newsRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 Label { width: parent.width; visible: modelData.publisherCount > 1; text: 
 //% "Full coverage · %1 publishers"
 qsTrId("current-full-coverage-1-publishers").arg(modelData.publisherCount); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeSmall }
 }
 menu: ContextMenu {
 MenuItem { visible: modelData.coverage && modelData.coverage.length > 1; text: 
 //% "Full coverage"
 qsTrId("current-full-coverage"); onClicked: navigationStack.push(Qt.resolvedUrl("CoveragePage.qml"), { reports: modelData.coverage, navigationStack: navigationStack }) }
 MenuItem { text: news.followedSources.indexOf(modelData.publisher)>=0 ? 
 //% "Unfollow publication"
 qsTrId("current-unfollow-publication") : 
 //% "Follow publication"
 qsTrId("current-follow-publication"); onClicked: news.followSource(modelData.publisher,news.followedSources.indexOf(modelData.publisher)<0) }
 MenuItem { text: 
 //% "Why this story?"
 qsTrId("current-why-this-story"); onClicked: navigationStack.push(Qt.resolvedUrl("ExplanationPage.qml"), { story: modelData }) }
 MenuItem { text: 
 //% "More like this"
 qsTrId("current-more-like-this"); onClicked: news.feedback(modelData.url,6) }
 MenuItem { text: 
 //% "Less like this"
 qsTrId("current-less-like-this"); onClicked: news.feedback(modelData.url,-6) }
 MenuItem { text: modelData.saved ? 
 //% "Remove saved article"
 qsTrId("current-remove-saved-article") : 
 //% "Save article"
 qsTrId("current-save-article"); onClicked: news.save(modelData.url) }
 }
 }
 ViewPlaceholder { enabled: !news.busy && newsList.count===0; text: 
 //% "No articles"
 qsTrId("current-no-articles"); hintText: 
 //% "Pull down to refresh"
 qsTrId("current-pull-down-to-refresh") }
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
 PageHeader { title: 
 //% "Settings"
 qsTrId("current-settings") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: 
 //% "Manage interests"
 qsTrId("current-manage-interests"); onClicked: navigationStack.push(Qt.resolvedUrl("InterestsPage.qml")) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: 
 //% "Reset learned interests"
 qsTrId("current-reset-learned-interests"); onClicked: resetRemorse.execute(
 //% "Reset learned interests"
 qsTrId("current-reset-learned-interests"), function() { news.resetLearning() }) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: 
 //% "News sources and edition"
 qsTrId("current-news-sources-and-edition"); onClicked: navigationStack.push(Qt.resolvedUrl("SourcesPage.qml")) }
 TextSwitch { width: parent.width; text: 
 //% "Download article photographs"
 qsTrId("current-download-article-photographs"); description: 
 //% "Images may use mobile data. Off by default."
 qsTrId("current-images-may-use-mobile-data-off-by-default"); checked: news.imagesEnabled; automaticCheck: false; onClicked: news.setImagesEnabled(!news.imagesEnabled) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: 
 //% "Clear photograph cache"
 qsTrId("current-clear-photograph-cache"); onClicked: cacheRemorse.execute(
 //% "Clear photographs and disable downloads"
 qsTrId("current-clear-photographs-and-disable-downloads"), function() { news.clearImageCache() }) }
 SectionHeader { text: 
 //% "Reading"
 qsTrId("current-reading") }
 TextSwitch { width: parent.width; text: 
 //% "Automatically load publisher articles"
 qsTrId("current-automatically-load-publisher-articles"); description: 
 //% "Connect to the publisher when opening an article. Off by default."
 qsTrId("current-connect-to-the-publisher-when-opening-an-article-off-by-default"); checked: news.autoLoadArticles; automaticCheck: false; onClicked: news.setAutoLoadArticles(!news.autoLoadArticles) }
 TextSwitch { width: parent.width; text: 
 //% "Hide read articles"
 qsTrId("current-hide-read-articles"); description: 
 //% "Saved articles remain visible."
 qsTrId("current-saved-articles-remain-visible"); checked: news.hideRead; automaticCheck: false; onClicked: news.setHideRead(!news.hideRead) }
 SectionHeader { text: 
 //% "About"
 qsTrId("current-about") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: 
 //% "Current 0.1.0 Alpha 2 — local news personalisation prototype."
 qsTrId("current-current-0-1-0-alpha-2-local-news-personalisation-prototype") }
 }
 }
 }
 }
 Component.onCompleted: news.refresh()
}
