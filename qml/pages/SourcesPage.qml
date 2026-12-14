import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var directory: news.sources
 property string filterText: ""
 property bool enabledOnly: false
 property string category: "all"
 property string countryFilter: "all"
 function countryName(code) {
  switch (code) {
   case "BE": return qsTrId("current-country-be")
   case "CY": return qsTrId("current-country-cy")
   case "DK": return qsTrId("current-country-dk")
   case "EE": return qsTrId("current-country-ee")
   case "FI": return qsTrId("current-country-fi")
   case "FR": return qsTrId("current-country-fr")
   case "GE": return qsTrId("current-country-ge")
   case "DE": return qsTrId("current-country-de")
   case "GR": return qsTrId("current-country-gr")
   case "HR": return qsTrId("current-country-hr")
   case "IS": return qsTrId("current-country-is")
   case "IE": return qsTrId("current-country-ie")
   case "IT": return qsTrId("current-country-it")
   case "LV": return qsTrId("current-country-lv")
   case "MT": return qsTrId("current-country-mt")
   case "NL": return qsTrId("current-country-nl")
   case "NO": return qsTrId("current-country-no")
   case "PL": return qsTrId("current-country-pl")
   case "PT": return qsTrId("current-country-pt")
   case "RO": return qsTrId("current-country-ro")
   case "RU": return qsTrId("current-country-ru")
   case "ES": return qsTrId("current-country-es")
   case "SE": return qsTrId("current-country-se")
   case "UA": return qsTrId("current-country-ua")
   case "GB": return qsTrId("current-country-gb")
   case "US": return qsTrId("current-country-us")
   case "AT": return qsTrId("current-country-at")
   case "CH": return qsTrId("current-country-ch")
   case "CZ": return qsTrId("current-country-cz")
   case "HU": return qsTrId("current-country-hu")
   case "LT": return qsTrId("current-country-lt")
   case "SI": return qsTrId("current-country-si")
   case "RS": return qsTrId("current-country-rs")
   case "AD": return qsTrId("current-country-ad")
   case "VA": return qsTrId("current-country-va")
   case "AZ": return qsTrId("current-country-az")
   case "TR": return qsTrId("current-country-tr")
   case "LU": return qsTrId("current-country-lu")
   case "MD": return qsTrId("current-country-md")
   case "MC": return qsTrId("current-country-mc")
   case "AM": return qsTrId("current-country-am")
   case "BY": return qsTrId("current-country-by")
   case "BA": return qsTrId("current-country-ba")
   case "BG": return qsTrId("current-country-bg")
   case "XK": return qsTrId("current-country-xk")
   case "ME": return qsTrId("current-country-me")
   case "MK": return qsTrId("current-country-mk")
   case "SK": return qsTrId("current-country-sk")
   case "AL": return qsTrId("current-country-al")
   case "SM": return qsTrId("current-country-sm")
   case "LI": return qsTrId("current-country-li")
   default: return code
  }
 }
 property var filteredSources: directory.filter(function(source) {
  var query = filterText.toLowerCase().trim()
  return (countryFilter === "all" || source.country === countryFilter) && (!enabledOnly || source.enabled) && (category === "all" || source.category === category) && (!query || [source.name,source.country,countryName(source.country),source.region,source.language,source.category].join(" ").toLowerCase().indexOf(query) >= 0)
 })
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: page.filteredSources
 header: Column {
 width: parent.width
 PageHeader { title: qsTrId("current-news-sources") }
 SearchField {
  width: parent.width
  placeholderText: qsTrId("current-search-publications")
  label: placeholderText
  onTextChanged: page.filterText = text
  EnterKey.onClicked: focus = false
 }
 ComboBox {
  width: parent.width
  label: qsTrId("current-country-filter")
  menu: ContextMenu {
   MenuItem { text: qsTrId("current-all-countries"); onClicked: page.countryFilter = "all" }
   MenuItem { text: page.countryName("BE"); onClicked: page.countryFilter = "BE" }
   MenuItem { text: page.countryName("CY"); onClicked: page.countryFilter = "CY" }
   MenuItem { text: page.countryName("DK"); onClicked: page.countryFilter = "DK" }
   MenuItem { text: page.countryName("EE"); onClicked: page.countryFilter = "EE" }
   MenuItem { text: page.countryName("FI"); onClicked: page.countryFilter = "FI" }
   MenuItem { text: page.countryName("FR"); onClicked: page.countryFilter = "FR" }
   MenuItem { text: page.countryName("GE"); onClicked: page.countryFilter = "GE" }
   MenuItem { text: page.countryName("DE"); onClicked: page.countryFilter = "DE" }
   MenuItem { text: page.countryName("GR"); onClicked: page.countryFilter = "GR" }
   MenuItem { text: page.countryName("HR"); onClicked: page.countryFilter = "HR" }
   MenuItem { text: page.countryName("IS"); onClicked: page.countryFilter = "IS" }
   MenuItem { text: page.countryName("IE"); onClicked: page.countryFilter = "IE" }
   MenuItem { text: page.countryName("IT"); onClicked: page.countryFilter = "IT" }
   MenuItem { text: page.countryName("LV"); onClicked: page.countryFilter = "LV" }
   MenuItem { text: page.countryName("MT"); onClicked: page.countryFilter = "MT" }
   MenuItem { text: page.countryName("NL"); onClicked: page.countryFilter = "NL" }
   MenuItem { text: page.countryName("NO"); onClicked: page.countryFilter = "NO" }
   MenuItem { text: page.countryName("PL"); onClicked: page.countryFilter = "PL" }
   MenuItem { text: page.countryName("PT"); onClicked: page.countryFilter = "PT" }
   MenuItem { text: page.countryName("RO"); onClicked: page.countryFilter = "RO" }
   MenuItem { text: page.countryName("RU"); onClicked: page.countryFilter = "RU" }
   MenuItem { text: page.countryName("ES"); onClicked: page.countryFilter = "ES" }
   MenuItem { text: page.countryName("SE"); onClicked: page.countryFilter = "SE" }
   MenuItem { text: page.countryName("UA"); onClicked: page.countryFilter = "UA" }
   MenuItem { text: page.countryName("GB"); onClicked: page.countryFilter = "GB" }
   MenuItem { text: page.countryName("AT"); onClicked: page.countryFilter = "AT" }
   MenuItem { text: page.countryName("CH"); onClicked: page.countryFilter = "CH" }
   MenuItem { text: page.countryName("CZ"); onClicked: page.countryFilter = "CZ" }
   MenuItem { text: page.countryName("HU"); onClicked: page.countryFilter = "HU" }
   MenuItem { text: page.countryName("LT"); onClicked: page.countryFilter = "LT" }
   MenuItem { text: page.countryName("SI"); onClicked: page.countryFilter = "SI" }
   MenuItem { text: page.countryName("RS"); onClicked: page.countryFilter = "RS" }
   MenuItem { text: page.countryName("AD"); onClicked: page.countryFilter = "AD" }
   MenuItem { text: page.countryName("VA"); onClicked: page.countryFilter = "VA" }
   MenuItem { text: page.countryName("AZ"); onClicked: page.countryFilter = "AZ" }
   MenuItem { text: page.countryName("TR"); onClicked: page.countryFilter = "TR" }
   MenuItem { text: page.countryName("LU"); onClicked: page.countryFilter = "LU" }
   MenuItem { text: page.countryName("MD"); onClicked: page.countryFilter = "MD" }
   MenuItem { text: page.countryName("MC"); onClicked: page.countryFilter = "MC" }
   MenuItem { text: page.countryName("AM"); onClicked: page.countryFilter = "AM" }
   MenuItem { text: page.countryName("BY"); onClicked: page.countryFilter = "BY" }
   MenuItem { text: page.countryName("BA"); onClicked: page.countryFilter = "BA" }
   MenuItem { text: page.countryName("BG"); onClicked: page.countryFilter = "BG" }
   MenuItem { text: page.countryName("XK"); onClicked: page.countryFilter = "XK" }
   MenuItem { text: page.countryName("ME"); onClicked: page.countryFilter = "ME" }
   MenuItem { text: page.countryName("MK"); onClicked: page.countryFilter = "MK" }
   MenuItem { text: page.countryName("SK"); onClicked: page.countryFilter = "SK" }
   MenuItem { text: page.countryName("AL"); onClicked: page.countryFilter = "AL" }
   MenuItem { text: page.countryName("SM"); onClicked: page.countryFilter = "SM" }
   MenuItem { text: page.countryName("LI"); onClicked: page.countryFilter = "LI" }
   MenuItem { text: page.countryName("US"); onClicked: page.countryFilter = "US" }
  }
 }
 TextSwitch {
  width: parent.width
  text: qsTrId("current-enabled-sources-only")
  checked: page.enabledOnly
  automaticCheck: false
  onClicked: page.enabledOnly = !page.enabledOnly
 }
 ComboBox {
  width: parent.width
  label: qsTrId("current-category")
  menu: ContextMenu {
   MenuItem { text: qsTrId("current-all-categories"); onClicked: page.category = "all" }
   MenuItem { text: qsTrId("current-general-news"); onClicked: page.category = "general" }
   MenuItem { text: qsTrId("current-technology"); onClicked: page.category = "technology" }
   MenuItem { text: qsTrId("current-sport"); onClicked: page.category = "sport" }
   MenuItem { text: qsTrId("current-business"); onClicked: page.category = "business" }
   MenuItem { text: qsTrId("current-science"); onClicked: page.category = "science" }
   MenuItem { text: qsTrId("current-culture"); onClicked: page.category = "culture" }
  }
 }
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
 description: page.countryName(modelData.country) + " · " + modelData.region + " · " + modelData.language + " · " + (modelData.active ? qsTrId("current-active") : qsTrId("current-inactive"))
 checked: modelData.enabled
 automaticCheck: false
 onClicked: news.setSourceEnabled(modelData.name,!modelData.enabled)
 }
 ViewPlaceholder { enabled: page.filteredSources.length === 0; text: qsTrId("current-no-news-sources") }
 VerticalScrollDecorator {}
 }
}
