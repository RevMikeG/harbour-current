import QtQuick 2.0
import Sailfish.Silica 1.0
import Sailfish.Share 1.0
Page {
 property var navigationStack
 id: page
 allowedOrientations: Orientation.All
 property var story: ({})
 property var details: ({})
 property int readingSize: news.readingSize
 property bool openRecorded: false
 property bool fetching: false
 property bool fetchFailed: false
 function loadPublisher() {
     fetching = true; fetchFailed = false; news.fetchArticle(story.url)
 }
 onStatusChanged: {
     if (status === PageStatus.Active && !openRecorded && story.url) {
         openRecorded = true
         news.feedback(story.url, 1)
         reload()
         if (news.autoLoadArticles && !details.publisherBody) loadPublisher()
     }
 }
 ShareAction {
     id: shareArticle
     title: qsTr("Share article")
     mimeType: "text/x-url"
     resources: [{ "type": "text/x-url", "linkTitle": page.story.title || "", "status": page.story.url || "", "name": "article.url", "data": page.story.url || "" }]
 }
 function reload() { details = news.articleDetails(story.url || "") }
 Component.onCompleted: reload()
 onStoryChanged: reload()
 Connections { target: news; onChanged: page.reload(); onArticleFetchFinished: { if (url === story.url) { page.fetching = false; page.fetchFailed = !ok; page.reload() } } }
 SilicaFlickable {
 anchors.fill: parent
 contentHeight: column.height + Theme.paddingLarge
 PullDownMenu {
 MenuItem { text: qsTr("Open in browser"); enabled: !!story.url; onClicked: Qt.openUrlExternally(story.url) }
 MenuItem { text: qsTr("Copy article link"); onClicked: Clipboard.text = story.url }
 MenuItem { text: details.saved ? qsTr("Remove saved article") : qsTr("Save article"); onClicked: news.save(story.url) }
 MenuItem { text: qsTr("Full coverage"); visible: story.coverage && story.coverage.length > 1; onClicked: navigationStack.push(Qt.resolvedUrl("CoveragePage.qml"), { reports: story.coverage, navigationStack: navigationStack }) }
 }
 Column {
 id: column
 width: parent.width
 spacing: Theme.paddingMedium
 PageHeader { title: qsTr("Article") }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: details.source || story.source || ""; color: Theme.highlightColor; textFormat: Text.PlainText; wrapMode: Text.Wrap }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: details.title || story.title || ""; font.pixelSize: Theme.fontSizeExtraLarge; textFormat: Text.PlainText; wrapMode: Text.Wrap }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: [details.author || "",details.published || ""].filter(function(s){return s.length>0}).join(" · "); color: Theme.secondaryColor; textFormat: Text.PlainText; wrapMode: Text.Wrap }
 Image {
 id: photo
 property string articleUrl: story.url || ""
 function updateImage() {
     source = news.imagesEnabled ? news.cachedImage(articleUrl) : ""
     if(news.imagesEnabled && articleUrl && !source.toString()) news.requestImage(articleUrl)
 }
 Component.onCompleted: updateImage()
 onArticleUrlChanged: updateImage()
 Connections {
     target: news
     onImageAvailable: { if(article === photo.articleUrl) photo.updateImage() }
     onImagePreferenceChanged: photo.updateImage()
     onImageRequestFinished: { if(!photo.source.toString()) photo.updateImage() }
 }
 visible: status === Image.Ready && news.imagesEnabled
 x: Theme.horizontalPageMargin
 width: parent.width-2*x
 height: visible && sourceSize.width > 0 ? Math.min(width * sourceSize.height / sourceSize.width, width * 0.85) : 0
 cache: false
 fillMode: Image.PreserveAspectFit
 asynchronous: true
 }
 ComboBox { width: parent.width; label: qsTr("Text size"); currentIndex: news.readingSize; menu: ContextMenu { MenuItem { text: qsTr("Small"); onClicked: news.setReadingSize(0) } MenuItem { text: qsTr("Normal"); onClicked: news.setReadingSize(1) } MenuItem { text: qsTr("Large"); onClicked: news.setReadingSize(2) } } }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: details.publisherBody ? qsTr("Extracted publisher text (may be incomplete)") : details.body ? qsTr("Publisher-provided feed content") : details.summary ? qsTr("Publisher-provided summary") : qsTr("No article text is available from this feed. Open the original website to read it."); color: Theme.secondaryColor; wrapMode: Text.Wrap }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; text: details.publisherBody || details.body || details.summary || ""; visible: text.length>0; textFormat: Text.PlainText; wrapMode: Text.Wrap; font.pixelSize: page.readingSize===0?Theme.fontSizeSmall:page.readingSize===2?Theme.fontSizeLarge:Theme.fontSizeMedium }
 Button { anchors.horizontalCenter: parent.horizontalCenter; visible: !details.publisherBody && !details.body; text: qsTr("Read original website"); onClicked: Qt.openUrlExternally(story.url) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; visible: !details.publisherBody; enabled: !page.fetching && !!story.url; text: qsTr("Load publisher article"); onClicked: page.loadPublisher() }
 BusyIndicator { anchors.horizontalCenter: parent.horizontalCenter; size: BusyIndicatorSize.Medium; running: page.fetching; visible: running }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; visible: page.fetchFailed; wrapMode: Text.Wrap; color: Theme.secondaryHighlightColor; text: qsTr("Publisher text unavailable. You can still read the original website.") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Share article"); enabled: !!story.url; onClicked: shareArticle.trigger() }
 SectionHeader { text: qsTr("Personalise your news") }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("More like this"); onClicked: news.feedback(story.url,6) }
 Button { anchors.horizontalCenter: parent.horizontalCenter; text: qsTr("Less like this"); onClicked: news.feedback(story.url,-6) }
 }
 VerticalScrollDecorator {}
 }
}
