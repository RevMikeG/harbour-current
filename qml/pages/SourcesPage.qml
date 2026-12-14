import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.sources
 header: Column {
 width: parent.width
 PageHeader { title: qsTr("News sources") }
 TextSwitch { width: parent.width; text: qsTr("Wider news discovery"); description: qsTr("Use GDELT to find additional news. General queries only; reading history stays local."); checked: news.discoveryEnabled; automaticCheck: false; onClicked: news.setDiscoveryEnabled(!news.discoveryEnabled) }
 ComboBox {
 width: parent.width
 label: qsTr("News language")
 currentIndex: news.language === "de" ? 1 : 0
 menu: ContextMenu {
 MenuItem { text: qsTr("English"); onClicked: news.setLanguage("en") }
 MenuItem { text: qsTr("German"); onClicked: news.setLanguage("de") }
 }
 }
 ComboBox {
 id: regionBox
 width: parent.width
 label: qsTr("Local region")
 property var regions: ["UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London","Germany","World"]
 currentIndex: Math.max(0,regions.indexOf(news.region))
 menu: ContextMenu {
 MenuItem { text: qsTr("United Kingdom"); onClicked: news.setRegion("UK") }
 MenuItem { text: qsTr("Yorkshire"); onClicked: news.setRegion("Yorkshire") }
 MenuItem { text: qsTr("Scotland"); onClicked: news.setRegion("Scotland") }
 MenuItem { text: qsTr("Wales"); onClicked: news.setRegion("Wales") }
 MenuItem { text: qsTr("Northern Ireland"); onClicked: news.setRegion("Northern Ireland") }
 MenuItem { text: qsTr("North West"); onClicked: news.setRegion("North West") }
 MenuItem { text: qsTr("London"); onClicked: news.setRegion("London") }
 MenuItem { text: qsTr("Germany"); onClicked: news.setRegion("Germany") }
 MenuItem { text: qsTr("World"); onClicked: news.setRegion("World") }
 }
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: qsTr("Refresh after changing your edition. Only active feeds are downloaded."); color: Theme.secondaryColor }
 }
 PullDownMenu { visible: !news.busy; MenuItem { text: qsTr("Refresh"); onClicked: news.refresh() } }
 delegate: TextSwitch {
 width: ListView.view.width
 text: modelData.name
 description: modelData.region + " · " + modelData.language + " · " + (modelData.active ? qsTr("Active") : qsTr("Inactive"))
 checked: modelData.enabled
 automaticCheck: false
 onClicked: news.setSourceEnabled(modelData.name,!modelData.enabled)
 }
 ViewPlaceholder { enabled: news.sources.length === 0; text: qsTr("No news sources") }
 VerticalScrollDecorator {}
 }
}
