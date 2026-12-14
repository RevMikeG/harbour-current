import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.sources
 header: Column {
 width: parent.width
 PageHeader { title: 
 //% "News sources"
 qsTrId("current-news-sources") }
 TextSwitch { width: parent.width; text: 
 //% "Wider news discovery"
 qsTrId("current-wider-news-discovery"); description: 
 //% "Use GDELT to find additional news. General queries only; reading history stays local."
 qsTrId("current-use-gdelt-to-find-additional-news-general-queries-only-reading-history-stays-local"); checked: news.discoveryEnabled; automaticCheck: false; onClicked: news.setDiscoveryEnabled(!news.discoveryEnabled) }
 ComboBox {
 width: parent.width
 label: 
 //% "News language"
 qsTrId("current-news-language")
 currentIndex: news.language === "de" ? 1 : 0
 menu: ContextMenu {
 MenuItem { text: 
 //% "English"
 qsTrId("current-english"); onClicked: news.setLanguage("en") }
 MenuItem { text: 
 //% "German"
 qsTrId("current-german"); onClicked: news.setLanguage("de") }
 }
 }
 ComboBox {
 id: regionBox
 width: parent.width
 label: 
 //% "Local region"
 qsTrId("current-local-region")
 property var regions: ["UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London","Germany","World"]
 currentIndex: Math.max(0,regions.indexOf(news.region))
 menu: ContextMenu {
 MenuItem { text: 
 //% "United Kingdom"
 qsTrId("current-united-kingdom"); onClicked: news.setRegion("UK") }
 MenuItem { text: 
 //% "Yorkshire"
 qsTrId("current-yorkshire"); onClicked: news.setRegion("Yorkshire") }
 MenuItem { text: 
 //% "Scotland"
 qsTrId("current-scotland"); onClicked: news.setRegion("Scotland") }
 MenuItem { text: 
 //% "Wales"
 qsTrId("current-wales"); onClicked: news.setRegion("Wales") }
 MenuItem { text: 
 //% "Northern Ireland"
 qsTrId("current-northern-ireland"); onClicked: news.setRegion("Northern Ireland") }
 MenuItem { text: 
 //% "North West"
 qsTrId("current-north-west"); onClicked: news.setRegion("North West") }
 MenuItem { text: 
 //% "London"
 qsTrId("current-london"); onClicked: news.setRegion("London") }
 MenuItem { text: 
 //% "Germany"
 qsTrId("current-germany"); onClicked: news.setRegion("Germany") }
 MenuItem { text: 
 //% "World"
 qsTrId("current-world"); onClicked: news.setRegion("World") }
 }
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: 
 //% "Refresh after changing your edition. Only active feeds are downloaded."
 qsTrId("current-refresh-after-changing-your-edition-only-active-feeds-are-downloaded"); color: Theme.secondaryColor }
 }
 PullDownMenu { visible: !news.busy; MenuItem { text: 
 //% "Refresh"
 qsTrId("current-refresh"); onClicked: news.refresh() } }
 delegate: TextSwitch {
 width: ListView.view.width
 text: modelData.name
 description: modelData.region + " · " + modelData.language + " · " + (modelData.active ? 
 //% "Active"
 qsTrId("current-active") : 
 //% "Inactive"
 qsTrId("current-inactive"))
 checked: modelData.enabled
 automaticCheck: false
 onClicked: news.setSourceEnabled(modelData.name,!modelData.enabled)
 }
 ViewPlaceholder { enabled: news.sources.length === 0; text: 
 //% "No news sources"
 qsTrId("current-no-news-sources") }
 VerticalScrollDecorator {}
 }
}
