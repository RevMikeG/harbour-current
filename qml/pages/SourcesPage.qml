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
   case "BE":
return /*% "Belgium" */ qsTrId("current-country-be")
   case "CY":
return /*% "Cyprus" */ qsTrId("current-country-cy")
   case "DK":
return /*% "Denmark" */ qsTrId("current-country-dk")
   case "EE":
return /*% "Estonia" */ qsTrId("current-country-ee")
   case "FI":
return /*% "Finland" */ qsTrId("current-country-fi")
   case "FR":
return /*% "France" */ qsTrId("current-country-fr")
   case "GE":
return /*% "Georgia" */ qsTrId("current-country-ge")
   case "DE":
return /*% "Germany" */ qsTrId("current-country-de")
   case "GR":
return /*% "Greece" */ qsTrId("current-country-gr")
   case "HR":
return /*% "Croatia" */ qsTrId("current-country-hr")
   case "IS":
return /*% "Iceland" */ qsTrId("current-country-is")
   case "IE":
return /*% "Ireland" */ qsTrId("current-country-ie")
   case "IT":
return /*% "Italy" */ qsTrId("current-country-it")
   case "LV":
return /*% "Latvia" */ qsTrId("current-country-lv")
   case "MT":
return /*% "Malta" */ qsTrId("current-country-mt")
   case "NL":
return /*% "Netherlands" */ qsTrId("current-country-nl")
   case "NO":
return /*% "Norway" */ qsTrId("current-country-no")
   case "PL":
return /*% "Poland" */ qsTrId("current-country-pl")
   case "PT":
return /*% "Portugal" */ qsTrId("current-country-pt")
   case "RO":
return /*% "Romania" */ qsTrId("current-country-ro")
   case "RU":
return /*% "Russia" */ qsTrId("current-country-ru")
   case "ES":
return /*% "Spain" */ qsTrId("current-country-es")
   case "SE":
return /*% "Sweden" */ qsTrId("current-country-se")
   case "UA":
return /*% "Ukraine" */ qsTrId("current-country-ua")
   case "GB":
return /*% "United Kingdom" */ qsTrId("current-country-gb")
   case "US":
return /*% "United States" */ qsTrId("current-country-us")
   case "AT":
return /*% "Austria" */ qsTrId("current-country-at")
   case "CH":
return /*% "Switzerland" */ qsTrId("current-country-ch")
   case "CZ":
return /*% "Czechia" */ qsTrId("current-country-cz")
   case "HU":
return /*% "Hungary" */ qsTrId("current-country-hu")
   case "LT":
return /*% "Lithuania" */ qsTrId("current-country-lt")
   case "SI":
return /*% "Slovenia" */ qsTrId("current-country-si")
   case "RS":
return /*% "Serbia" */ qsTrId("current-country-rs")
   case "AD":
return /*% "Andorra" */ qsTrId("current-country-ad")
   case "VA":
return /*% "Vatican City" */ qsTrId("current-country-va")
   case "AZ":
return /*% "Azerbaijan" */ qsTrId("current-country-az")
   case "TR":
return /*% "Turkey" */ qsTrId("current-country-tr")
   case "LU":
return /*% "Luxembourg" */ qsTrId("current-country-lu")
   case "MD":
return /*% "Moldova" */ qsTrId("current-country-md")
   case "MC":
return /*% "Monaco" */ qsTrId("current-country-mc")
   case "AM":
return /*% "Armenia" */ qsTrId("current-country-am")
   case "BY":
return /*% "Belarus" */ qsTrId("current-country-by")
   case "BA":
return /*% "Bosnia and Herzegovina" */ qsTrId("current-country-ba")
   case "BG":
return /*% "Bulgaria" */ qsTrId("current-country-bg")
   case "XK":
return /*% "Kosovo" */ qsTrId("current-country-xk")
   case "ME":
return /*% "Montenegro" */ qsTrId("current-country-me")
   case "MK":
return /*% "North Macedonia" */ qsTrId("current-country-mk")
   case "SK":
return /*% "Slovakia" */ qsTrId("current-country-sk")
   case "AL":
return /*% "Albania" */ qsTrId("current-country-al")
   case "SM":
return /*% "San Marino" */ qsTrId("current-country-sm")
   case "LI":
return /*% "Liechtenstein" */ qsTrId("current-country-li")
   default: return code
  }
 }
 function countryCodes() {
  var codes = ["BE","CY","DK","EE","FI","FR","GE","DE","GR","HR","IS","IE","IT","LV","MT","NL","NO","PL","PT","RO","RU","ES","SE","UA","GB","US","AT","CH","CZ","HU","LT","SI","RS","AD","VA","AZ","TR","LU","MD","MC","AM","BY","BA","BG","XK","ME","MK","SK","AL","SM","LI"]
  for(var i=0;i<directory.length;i++) if(codes.indexOf(directory[i].country)<0) codes.push(directory[i].country)
  return codes
 }
 property var countryChoices: countryCodes().map(function(code) { return {code: code, label: page.countryName(code)} }).sort(function(a,b) { return a.label.toLocaleLowerCase().localeCompare(b.label.toLocaleLowerCase()) })
 property var categoryChoices: [{code:"general",label:
//% "General news"
qsTrId("current-general-news")},{code:"technology",label:
//% "Technology"
qsTrId("current-technology")},{code:"sport",label:
//% "Sport"
qsTrId("current-sport")},{code:"business",label:
//% "Business"
qsTrId("current-business")},{code:"science",label:
//% "Science"
qsTrId("current-science")},{code:"culture",label:
//% "Culture"
qsTrId("current-culture")},{code:"politics",label:
//% "Politics"
qsTrId("current-politics")},{code:"education",label:
//% "Education"
qsTrId("current-education")},{code:"academia",label:
//% "Academia"
qsTrId("current-academia")},{code:"church",label:
//% "Church"
qsTrId("current-church")}].sort(function(a,b) { return a.label.toLocaleLowerCase().localeCompare(b.label.toLocaleLowerCase()) })
 property var filteredSources: directory.filter(function(source) {
  var query = filterText.toLowerCase().trim()
  return (countryFilter === "all" || source.country === countryFilter) && (!enabledOnly || source.enabled) && (category === "all" || source.category === category) && (!query || [source.name,source.country,countryName(source.country),source.region,source.language,source.category].join(" ").toLowerCase().indexOf(query) >= 0)
 }).sort(function(a,b) { return a.name.toLocaleLowerCase().localeCompare(b.name.toLocaleLowerCase()) })
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: page.filteredSources
 header: Column {
 width: parent.width
 PageHeader { title:
//% "News sources"
qsTrId("current-news-sources") }
 SearchField {
  width: parent.width
  placeholderText:
//% "Search publications"
qsTrId("current-search-publications")
  label: placeholderText
  onTextChanged: page.filterText = text
  EnterKey.onClicked: focus = false
 }
 ComboBox {
  width: parent.width
  label:
//% "Country"
qsTrId("current-country-filter")
  menu: ContextMenu {
   MenuItem { text:
//% "All countries"
qsTrId("current-all-countries"); onClicked: page.countryFilter = "all" }
   Repeater {
    model: page.countryChoices
    MenuItem { text: modelData.label; onClicked: page.countryFilter = modelData.code }
   }
  }
 }
 TextSwitch {
  width: parent.width
  text:
//% "Enabled sources only"
qsTrId("current-enabled-sources-only")
  checked: page.enabledOnly
  automaticCheck: false
  onClicked: page.enabledOnly = !page.enabledOnly
 }
 ComboBox {
  width: parent.width
  label:
//% "Category"
qsTrId("current-category")
  menu: ContextMenu {
   MenuItem { text:
//% "All categories"
qsTrId("current-all-categories"); onClicked: page.category = "all" }
   Repeater {
    model: page.categoryChoices
    MenuItem { text: modelData.label; onClicked: page.category = modelData.code }
   }
  }
 }
 TextSwitch { width: parent.width; text:
//% "Wider news discovery"
qsTrId("current-wider-news-discovery"); description:
//% "Use GDELT to find additional news. General queries only; reading history stays local."
qsTrId("current-use-gdelt-to-find-additional-news-general-queries-only-reading-history-stays-local"); checked: news.discoveryEnabled; automaticCheck: false; onClicked: news.setDiscoveryEnabled(!news.discoveryEnabled) }
 Button {
  anchors.horizontalCenter: parent.horizontalCenter
  text:
//% "News editions and languages"
qsTrId("current-edition-preferences")
  onClicked: pageStack.push(Qt.resolvedUrl("EditionsPage.qml"),{countries:page.countryChoices})
 }
 Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
//% "Refresh after changing your edition. Only active feeds are downloaded."
qsTrId("current-refresh-after-changing-your-edition-only-active-feeds-are-downloaded"); color: Theme.secondaryColor }
 }
 PullDownMenu {
  MenuItem { text:
//% "Feed health"
qsTrId("current-feed-health"); onClicked: pageStack.push(Qt.resolvedUrl("FeedHealthPage.qml")) }
  MenuItem { text:
//% "Custom subscriptions"
qsTrId("current-custom-manage"); onClicked: pageStack.push(Qt.resolvedUrl("CustomSourcesPage.qml"), {countries: page.countryChoices, categories: page.categoryChoices}) }
  MenuItem { text:
//% "Refresh"
qsTrId("current-refresh"); enabled: !news.busy && !news.validatingSource; onClicked: news.refresh() }
 }
 delegate: TextSwitch {
 width: ListView.view.width
 text: modelData.name
 description: page.countryName(modelData.country) + " · " + modelData.region + " · " + modelData.language + " · " + (modelData.active ?
//% "Active"
qsTrId("current-active") :
//% "Inactive"
qsTrId("current-inactive"))
 checked: modelData.enabled
 automaticCheck: false
 onClicked: news.setSourceEnabled(modelData.name,!modelData.enabled)
 }
 ViewPlaceholder { enabled: page.filteredSources.length === 0; text:
//% "No news sources"
qsTrId("current-no-news-sources") }
 VerticalScrollDecorator {}
 }
}
