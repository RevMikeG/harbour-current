import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var countries: []
 property var categories: []
 property string existingName: ""
 property string initialUrl: ""
 property string initialCountry: "GB"
 property string initialCategory: "general"
 property string initialLanguage: "en"
 property string selectedCountry: initialCountry
 property string selectedCategory: initialCategory
 property bool submitted: false
 Connections {
  target: news
  onCustomValidationChanged: { if(page.submitted && !news.validatingSource && news.customSourceStatus ===
//% "Subscription updated."
qsTrId("current-custom-updated")) pageStack.pop() }
 }
 function indexOfCode(list,code) { for(var i=0;i<list.length;i++) if(list[i].code===code) return i; return 0 }
 allowedOrientations: Orientation.All
 SilicaFlickable {
  anchors.fill: parent
  contentHeight: fields.height + Theme.paddingLarge
  VerticalScrollDecorator {}
  Column {
   id: fields
   width: parent.width
   spacing: Theme.paddingMedium
   PageHeader { title: page.existingName ?
//% "Edit subscription details"
qsTrId("current-custom-edit") :
//% "Add subscription"
qsTrId("current-custom-add") }
   TextField {
    id: feedUrl
    text: page.initialUrl
    width: parent.width
    label:
//% "RSS or Atom URL"
qsTrId("current-custom-url")
    placeholderText: "https://"
    inputMethodHints: Qt.ImhUrlCharactersOnly | Qt.ImhNoPredictiveText
    enabled: !news.validatingSource
    EnterKey.onClicked: focus=false
   }
   TextField {
    id: feedName
    text: page.existingName
    width: parent.width
    label:
//% "Publication name (optional)"
qsTrId("current-custom-name")
    placeholderText: label
    enabled: !news.validatingSource
    EnterKey.onClicked: focus=false
   }
   ComboBox {
    width: parent.width
    label:
//% "Country"
qsTrId("current-country-filter")
    currentIndex: page.indexOfCode(page.countries,page.selectedCountry)
    enabled: !news.validatingSource
    menu: ContextMenu {
     Repeater { model: page.countries; MenuItem { text: modelData.label; onClicked: page.selectedCountry=modelData.code } }
    }
   }
   ComboBox {
    width: parent.width
    label:
//% "Category"
qsTrId("current-category")
    currentIndex: page.indexOfCode(page.categories,page.selectedCategory)
    enabled: !news.validatingSource
    menu: ContextMenu {
     Repeater { model: page.categories; MenuItem { text: modelData.label; onClicked: page.selectedCategory=modelData.code } }
    }
   }
   TextField {
    id: feedLanguage
    width: parent.width
    label:
//% "Language code (e.g. en, de)"
qsTrId("current-custom-language")
    text: page.initialLanguage
    inputMethodHints: Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText
    enabled: !news.validatingSource
    EnterKey.onClicked: focus=false
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
//% "Enter a direct HTTPS feed address. Country and category are used for filtering."
qsTrId("current-custom-help"); color: Theme.secondaryColor }
   Button {
    anchors.horizontalCenter: parent.horizontalCenter
    text: page.existingName ?
//% "Save changes"
qsTrId("current-custom-save") :
//% "Add subscription"
qsTrId("current-custom-add")
    enabled: !news.busy && !news.validatingSource && feedUrl.text.length>8 && /^[a-z]{2,3}$/.test(feedLanguage.text.trim().toLowerCase())
    onClicked: {
     page.submitted=true
     if(page.existingName) {
      news.editCustomSource(page.existingName,feedUrl.text,feedName.text,page.selectedCountry,page.selectedCategory,feedLanguage.text.trim().toLowerCase())
     } else news.addCustomSource(feedUrl.text,feedName.text,page.selectedCountry,page.selectedCategory,feedLanguage.text.trim().toLowerCase())
    }
   }
   BusyIndicator { anchors.horizontalCenter: parent.horizontalCenter; running: news.validatingSource; visible: running; size: BusyIndicatorSize.Medium }
   Label { visible: page.submitted; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: news.customSourceStatus }
  }
 }
}
