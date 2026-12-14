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
   PageHeader { title: page.exportMode ? qsTrId("current-opml-export") : qsTrId("current-opml-import") }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: page.exportMode ? qsTrId("current-opml-export-help") : qsTrId("current-opml-import-help"); color: Theme.secondaryColor }
   TextArea {
    id: xmlText
    width: parent.width
    text: page.exportMode ? news.exportOpml() : ""
    readOnly: page.exportMode
    placeholderText: qsTrId("current-opml-paste")
    inputMethodHints: Qt.ImhNoPredictiveText | Qt.ImhNoAutoUppercase
    onTextChanged: { page.preview=null; page.resultText="" }
   }
   Button {
    visible: page.exportMode
    anchors.horizontalCenter: parent.horizontalCenter
    text: qsTrId("current-opml-select")
    onClicked: { xmlText.forceActiveFocus(); xmlText.selectAll(); xmlText.copy() }
   }
   Button {
    visible: !page.exportMode
    anchors.horizontalCenter: parent.horizontalCenter
    text: qsTrId("current-opml-preview")
    enabled: xmlText.text.length>0 && !news.busy && !news.validatingSource
    onClicked: { xmlText.focus=false; page.preview=news.previewOpml(xmlText.text); page.resultText="" }
   }
   Label {
    visible: !page.exportMode && page.preview!==null
    x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap
    text: !page.preview ? "" : !page.preview.valid ? qsTrId("current-opml-invalid") : qsTrId("current-opml-summary").arg(page.preview.rows.length).arg(page.preview.skipped)
   }
   Repeater {
    model: page.preview && page.preview.valid ? page.preview.rows : []
    Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; textFormat: Text.PlainText; text: modelData.name + (modelData.existing ? " · " + qsTrId("current-opml-existing") : "") }
   }
   Button {
    visible: !page.exportMode && page.preview!==null && page.preview.valid
    anchors.horizontalCenter: parent.horizontalCenter
    text: qsTrId("current-opml-confirm")
    enabled: !news.busy && !news.validatingSource
    onClicked: {
     var count=news.importOpml(xmlText.text)
     page.preview=null
     page.resultText=count<0 ? qsTrId("current-opml-invalid") : qsTrId("current-opml-imported").arg(count)
    }
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: page.resultText }
  }
 }
}
