import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property bool exportMode: false
 property var preview: null
 property string resultText: ""
 allowedOrientations: Orientation.All
 SilicaFlickable {
  anchors.fill: parent
  contentHeight: content.height + Theme.paddingLarge
  VerticalScrollDecorator {}
  Column {
   id: content
   width: parent.width
   spacing: Theme.paddingMedium
   PageHeader { title: page.exportMode ?
//% "Export OPML"
qsTrId("current-opml-export") :
//% "Import OPML"
qsTrId("current-opml-import") }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: page.exportMode ?
//% "Copy this OPML text into a file ending in .opml. Only enabled subscriptions are exported."
qsTrId("current-opml-export-help") :
//% "Paste OPML text from another reader. Review the list before importing. New subscriptions remain disabled until you enable them. Existing subscriptions are unchanged."
qsTrId("current-opml-import-help"); color: Theme.secondaryColor }
   TextArea {
    id: xmlText
    width: parent.width
    text: page.exportMode ? news.exportOpml() : ""
    readOnly: page.exportMode
    placeholderText:
//% "Paste OPML text"
qsTrId("current-opml-paste")
    inputMethodHints: Qt.ImhNoPredictiveText | Qt.ImhNoAutoUppercase
    onTextChanged: { page.preview=null; page.resultText="" }
   }
   Button {
    visible: page.exportMode
    anchors.horizontalCenter: parent.horizontalCenter
    text:
//% "Copy OPML"
qsTrId("current-opml-select")
    onClicked: { xmlText.forceActiveFocus(); xmlText.selectAll(); xmlText.copy() }
   }
   Button {
    visible: !page.exportMode
    anchors.horizontalCenter: parent.horizontalCenter
    text:
//% "Preview subscriptions"
qsTrId("current-opml-preview")
    enabled: xmlText.text.length>0 && !news.busy && !news.validatingSource
    onClicked: { xmlText.focus=false; page.preview=news.previewOpml(xmlText.text); page.resultText="" }
   }
   Label {
    visible: !page.exportMode && page.preview!==null
    x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap
    text: !page.preview ? "" : !page.preview.valid ?
//% "Invalid or oversized OPML document."
qsTrId("current-opml-invalid") :
//% "%1 entries, %2 skipped"
qsTrId("current-opml-summary").arg(page.preview.rows.length).arg(page.preview.skipped)
   }
   Repeater {
    model: page.preview && page.preview.valid ? page.preview.rows : []
    Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: modelData.name + (modelData.existing ? " · " +
//% "Already in directory"
qsTrId("current-opml-existing") : "") }
   }
   Button {
    visible: !page.exportMode && page.preview!==null && page.preview.valid
    anchors.horizontalCenter: parent.horizontalCenter
    text:
//% "Import subscriptions"
qsTrId("current-opml-confirm")
    enabled: !news.busy && !news.validatingSource
    onClicked: {
     var count=news.importOpml(xmlText.text)
     page.preview=null
     page.resultText=count<0 ?
//% "Invalid or oversized OPML document."
qsTrId("current-opml-invalid") :
//% "%1 new subscriptions imported. Enable them in News sources."
qsTrId("current-opml-imported").arg(count)
    }
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: page.resultText }
  }
 }
}
