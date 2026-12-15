import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 property var navigationStack
 id: page
 Timer { id: editionReset; interval: 0; repeat: false; onTriggered: editionBox.currentIndex=editionBox.lastEdition }
 property double clockNow: Date.now()
 Timer { interval: 60000; running: page.status === PageStatus.Active; repeat: true; onTriggered: page.clockNow = Date.now() }
 function publicationAge(timestamp) {
     var seconds = Math.max(0, Math.floor(clockNow/1000 - Number(timestamp)))
     if (seconds < 60) return qsTrId("current-just-now")
     if (seconds < 3600) return qsTrId("current-n-minute-s-ago", Math.floor(seconds/60))
     if (seconds < 86400) return qsTrId("current-n-hour-s-ago", Math.floor(seconds/3600))
     if (seconds < 604800) return qsTrId("current-n-day-s-ago", Math.floor(seconds/86400))
     return Qt.formatDateTime(new Date(Number(timestamp)*1000), Qt.DefaultLocaleShortDate)
 }
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.articles
 header: Column {
 width: parent.width
 PageHeader { title: qsTrId("current-current") }
 ComboBox {
 id: editionBox
 property int lastEdition: 0
 width: parent.width
 label: qsTrId("current-edition")
 menu: ContextMenu {
 MenuItem { text: qsTrId("current-for-you"); onClicked: { editionBox.lastEdition=0; news.selectMode("personal") } }
 MenuItem { text: qsTrId("current-headlines"); onClicked: { editionBox.lastEdition=1; news.selectMode("headlines") } }
 MenuItem { text: qsTrId("current-local"); onClicked: { editionBox.lastEdition=2; news.selectMode("local") } }
 MenuItem { text: qsTrId("current-following"); onClicked: { editionBox.lastEdition=3; news.selectMode("following") } }
 MenuItem { text: qsTrId("current-saved"); onClicked: { editionBox.lastEdition=4; news.selectMode("saved") } }
 MenuItem { text: qsTrId("current-subscriptions"); onClicked: { navigationStack.push(Qt.resolvedUrl("SubscriptionsPage.qml"),{navigationStack:page.navigationStack}); editionReset.restart() } }
 }
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: news.status; color: Theme.secondaryHighlightColor }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: !!news.refreshSummary; wrapMode: Text.Wrap; text: news.refreshSummary; color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 }
 PullDownMenu {
 MenuItem { text: qsTrId("current-settings"); onClicked: navigationStack.push(settingsPage) }
 MenuItem { text: qsTrId("current-search"); onClicked: navigationStack.push(Qt.resolvedUrl("SearchPage.qml"), { navigationStack: navigationStack }) }
 MenuItem { text: qsTrId("current-manage-following"); onClicked: navigationStack.push(Qt.resolvedUrl("FollowingPage.qml")) }
 MenuItem { text: qsTrId("current-refresh"); enabled: !news.busy; onClicked: news.refresh() }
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
 Label { width: parent.width; text: (modelData.read ? qsTrId("current-read") + " · " : "") + modelData.source + (modelData.published ? " · " + page.publicationAge(modelData.published) : ""); textFormat: Text.PlainText; color: newsRow.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 Label { width: parent.width; visible: modelData.publisherCount > 1; text: qsTrId("current-full-coverage-1-publishers").arg(modelData.publisherCount); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeSmall }
 }
 menu: ContextMenu {
 MenuItem { visible: modelData.coverage && modelData.coverage.length > 1; text: qsTrId("current-full-coverage"); onClicked: navigationStack.push(Qt.resolvedUrl("CoveragePage.qml"), { reports: modelData.coverage, navigationStack: navigationStack }) }
 MenuItem { text: news.followedSources.indexOf(modelData.publisher)>=0 ? qsTrId("current-unfollow-publication") : qsTrId("current-follow-publication"); onClicked: news.followSource(modelData.publisher,news.followedSources.indexOf(modelData.publisher)<0) }
 MenuItem { text: qsTrId("current-view-publication"); visible: news.hasPublication(modelData.source); onClicked: navigationStack.push(Qt.resolvedUrl("PublicationPage.qml"),{publication:modelData.source,navigationStack:page.navigationStack}) }
 MenuItem { text: qsTrId("current-why-this-story"); onClicked: navigationStack.push(Qt.resolvedUrl("ExplanationPage.qml"), { story: modelData }) }
 MenuItem { text: qsTrId("current-more-like-this"); onClicked: news.feedback(modelData.url,6) }
 MenuItem { text: qsTrId("current-less-like-this"); onClicked: news.feedback(modelData.url,-6) }
 MenuItem { text: modelData.saved ? qsTrId("current-remove-saved-article") : qsTrId("current-save-article"); onClicked: news.save(modelData.url) }
 }
 }
 ViewPlaceholder { enabled: !news.busy && news.articles.length===0; text: qsTrId("current-no-articles"); hintText: qsTrId("current-pull-down-to-refresh") }
 VerticalScrollDecorator {}
 }
 Component {
 id: settingsPage
 Page {
 allowedOrientations: Orientation.All
 RemorsePopup { id: resetRemorse }
 RemorsePopup { id: cacheRemorse }
 RemorsePopup { id: neuralRemorse }
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: settingsColumn.height + Theme.paddingLarge
 VerticalScrollDecorator {}
 Column {
 id: settingsColumn
 width: parent.width
 spacing: Theme.paddingMedium
 PageHeader { title: qsTrId("current-settings") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-manage-interests"); onClicked: navigationStack.push(Qt.resolvedUrl("InterestsPage.qml")) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-reset-learned-interests"); onClicked: resetRemorse.execute(qsTrId("current-reset-learned-interests"), function() { news.resetLearning() }) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-feed-health"); onClicked: navigationStack.push(Qt.resolvedUrl("FeedHealthPage.qml"),{navigationStack:page.navigationStack}) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-news-sources-and-edition"); onClicked: navigationStack.push(Qt.resolvedUrl("SourcesPage.qml")) }
 TextSwitch { width: parent.width; text: qsTrId("current-download-article-photographs"); description: qsTrId("current-images-may-use-mobile-data-off-by-default"); checked: news.imagesEnabled; automaticCheck: false; onClicked: news.setImagesEnabled(!news.imagesEnabled) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-clear-photograph-cache"); onClicked: cacheRemorse.execute(qsTrId("current-clear-photographs-and-disable-downloads"), function() { news.clearImageCache() }) }
 SectionHeader { visible: news.neuralAvailable; text: qsTrId("current-neural-settings") }
 TextSwitch { visible: news.neuralAvailable; width: parent.width; text: qsTrId("current-neural-recommendations"); description: qsTrId("current-neural-recommendations-desc"); checked: news.neuralRecommendations; automaticCheck: false; onClicked: news.setNeuralRecommendations(!news.neuralRecommendations) }
 TextSwitch { visible: news.neuralAvailable; width: parent.width; text: qsTrId("current-neural-coverage"); description: qsTrId("current-neural-coverage-desc"); checked: news.neuralCoverage; automaticCheck: false; onClicked: news.setNeuralCoverage(!news.neuralCoverage) }
 Label { visible: news.neuralAvailable; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: news.neuralStatus; color: Theme.secondaryColor }
 Label { visible: news.neuralAvailable; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTrId("current-neural-privacy"); color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
 Button { visible: news.neuralAvailable; anchors.horizontalCenter: parent.horizontalCenter; text: qsTrId("current-neural-clear-cache"); onClicked: neuralRemorse.execute(qsTrId("current-neural-clear-cache"),function(){news.clearNeuralCache()}) }
 SectionHeader { text: qsTrId("current-reading") }
 TextSwitch { width: parent.width; text: qsTrId("current-automatically-load-publisher-articles"); description: qsTrId("current-connect-to-the-publisher-when-opening-an-article-off-by-default"); checked: news.autoLoadArticles; automaticCheck: false; onClicked: news.setAutoLoadArticles(!news.autoLoadArticles) }
 TextSwitch { width: parent.width; text: qsTrId("current-hide-read-articles"); description: qsTrId("current-saved-articles-remain-visible"); checked: news.hideRead; automaticCheck: false; onClicked: news.setHideRead(!news.hideRead) }
 SectionHeader { text: qsTrId("current-about") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTrId("current-about-version").arg(news.applicationVersion) }
 }
 }
 }
 }
 Timer { interval: 2000; running: true; repeat: false; onTriggered: news.startupRefresh() }
}
