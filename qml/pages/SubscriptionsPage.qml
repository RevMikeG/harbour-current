import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var navigationStack
 property string query: ""
 property var publications: news.sources.filter(function(s){return s.enabled && (!page.query || s.name.toLocaleLowerCase().indexOf(page.query.toLocaleLowerCase().trim())>=0)}).sort(function(a,b){return a.name.toLocaleLowerCase().localeCompare(b.name.toLocaleLowerCase())})
 allowedOrientations: Orientation.All
 SilicaListView {
  anchors.fill: parent
  model: page.publications
  header: Column {
   width: parent.width
   PageHeader { title:
//% "My subscriptions"
qsTrId("current-my-subscriptions") }
   SearchField {
    width: parent.width
    label:
//% "Search publications"
qsTrId("current-search-publications")
    placeholderText: label
    onTextChanged: page.query=text
    EnterKey.onClicked: focus=false
   }
  }
  delegate: ListItem {
   width: ListView.view.width
   contentHeight: Math.max(Theme.itemSizeMedium,publicationLabel.height+2*Theme.paddingMedium)
   onClicked: page.navigationStack.push(Qt.resolvedUrl("PublicationPage.qml"),{publication:modelData.name,navigationStack:page.navigationStack})
   Label {
    id: publicationLabel
    x: Theme.horizontalPageMargin
    width: parent.width-2*x
    anchors.verticalCenter: parent.verticalCenter
    wrapMode: Text.Wrap
    textFormat: Text.PlainText
    text: modelData.name
    color: parent.highlighted ? Theme.highlightColor : Theme.primaryColor
   }
  }
  ViewPlaceholder { enabled: page.publications.length===0; text:
//% "No matching subscriptions"
qsTrId("current-no-subscriptions") }
  VerticalScrollDecorator {}
 }
}
