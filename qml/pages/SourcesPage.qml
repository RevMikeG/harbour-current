import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.sources
 header: Column {
 width: parent.width
 PageHeader { title: qsTrId("current-news-sources") }
 TextSwitch { width: parent.width; text: qsTrId("current-wider-news-discovery"); description: qsTrId("current-use-gdelt-to-find-additional-news-general-queries-only-reading-history-stays-local"); checked: news.discoveryEnabled; automaticCheck: false; onClicked: news.setDiscoveryEnabled(!news.discoveryEnabled) }
 ComboBox {
 width: parent.width
 label: qsTrId("current-news-language")
 currentIndex: news.language === "de" ? 1 : 0
 menu: ContextMenu {
 MenuItem { text: qsTrId("current-english"); onClicked: news.setLanguage("en") }
 MenuItem { text: qsTrId("current-german"); onClicked: news.setLanguage("de") }
 }
 }
 ComboBox {
 id: regionBox
 width: parent.width
 label: qsTrId("current-local-region")
 property var regions: ["UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London","Germany","World"]
 currentIndex: Math.max(0,regions.indexOf(news.region))
 menu: ContextMenu {
 MenuItem { text: qsTrId("current-united-kingdom"); onClicked: news.setRegion("UK") }
 MenuItem { text: qsTrId("current-yorkshire"); onClicked: news.setRegion("Yorkshire") }
 MenuItem { text: qsTrId("current-scotland"); onClicked: news.setRegion("Scotland") }
 MenuItem { text: qsTrId("current-wales"); onClicked: news.setRegion("Wales") }
 MenuItem { text: qsTrId("current-northern-ireland"); onClicked: news.setRegion("Northern Ireland") }
 MenuItem { text: qsTrId("current-north-west"); onClicked: news.setRegion("North West") }
 MenuItem { text: qsTrId("current-london"); onClicked: news.setRegion("London") }
 MenuItem { text: qsTrId("current-germany"); onClicked: news.setRegion("Germany") }
 MenuItem { text: qsTrId("current-world"); onClicked: news.setRegion("World") }
 }
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTrId("current-refresh-after-changing-your-edition-only-active-feeds-are-downloaded"); color: Theme.secondaryColor }
 }
 PullDownMenu { visible: !news.busy; MenuItem { text: qsTrId("current-refresh"); onClicked: news.refresh() } }
 delegate: TextSwitch {
 width: ListView.view.width
 text: modelData.name
 description: modelData.region + " · " + modelData.language + " · " + (modelData.active ? qsTrId("current-active") : qsTrId("current-inactive"))
 checked: modelData.enabled
 automaticCheck: false
 onClicked: news.setSourceEnabled(modelData.name,!modelData.enabled)
 }
 ViewPlaceholder { enabled: news.sources.length === 0; text: qsTrId("current-no-news-sources") }
 VerticalScrollDecorator {}
 }
}
