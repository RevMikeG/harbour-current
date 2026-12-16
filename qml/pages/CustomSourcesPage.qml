import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var countries: []
 property var categories: []
 property var customSources: news.sources.filter(function(source) { return source.custom }).sort(function(a,b) { return a.name.toLocaleLowerCase().localeCompare(b.name.toLocaleLowerCase()) })
 allowedOrientations: Orientation.All
 SilicaListView {
  anchors.fill: parent
  model: page.customSources
  header: Column {
   width: parent.width
   PageHeader { title:
//% "Custom subscriptions"
qsTrId("current-custom-manage") }
   Button {
    anchors.horizontalCenter: parent.horizontalCenter
    text:
//% "Add subscription"
qsTrId("current-custom-add")
    enabled: !news.busy && !news.validatingSource
    onClicked: pageStack.push(Qt.resolvedUrl("CustomSourcePage.qml"), {countries: page.countries, categories: page.categories})
   }
  }
  PullDownMenu {
   MenuItem { text:
//% "Import OPML"
qsTrId("current-opml-import"); enabled: !news.busy && !news.validatingSource; onClicked: pageStack.push(Qt.resolvedUrl("OpmlPage.qml"),{exportMode:false}) }
   MenuItem { text:
//% "Export OPML"
qsTrId("current-opml-export"); onClicked: pageStack.push(Qt.resolvedUrl("OpmlPage.qml"),{exportMode:true}) }
  }
  delegate: ListItem {
   id: customRow
   width: ListView.view.width
   contentHeight: Theme.itemSizeLarge
   property string sourceName: modelData.name
   property string sourceUrl: modelData.url
   property string sourceCountry: modelData.country
   property string sourceCategory: modelData.category
   property string sourceLanguage: modelData.language
   menu: ContextMenu {
    MenuItem {
     text:
//% "Edit subscription details"
qsTrId("current-custom-edit")
     enabled: !news.busy && !news.validatingSource
     onClicked: pageStack.push(Qt.resolvedUrl("CustomSourcePage.qml"), {countries:page.countries,categories:page.categories,existingName:customRow.sourceName,initialUrl:customRow.sourceUrl,initialCountry:customRow.sourceCountry,initialCategory:customRow.sourceCategory,initialLanguage:customRow.sourceLanguage})
    }
    MenuItem {
     text:
//% "Remove subscription"
qsTrId("current-custom-remove")
     enabled: !news.busy && !news.validatingSource
     onClicked: customRow.remorseAction(
//% "Remove subscription"
qsTrId("current-custom-remove"),function(){news.removeCustomSource(customRow.sourceName)})
    }
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; anchors.verticalCenter: parent.verticalCenter; text: customRow.sourceName; truncationMode: TruncationMode.Fade; textFormat: Text.PlainText; color: customRow.highlighted ? Theme.highlightColor : Theme.primaryColor }
  }
  ViewPlaceholder { enabled: page.customSources.length===0; text:
//% "No custom subscriptions"
qsTrId("current-custom-empty") }
  VerticalScrollDecorator {}
 }
}
