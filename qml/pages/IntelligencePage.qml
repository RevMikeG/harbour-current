import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: intelligencePage
 allowedOrientations: Orientation.All
 property var manager: news.modelManager
 RemorsePopup { id: neuralRemorse }
 RemorsePopup { id: resetRemorse }
 RemorsePopup { id: removeRemorse }
 function modelStatus(state) {
  switch(state) {
  case "installed": return (
   //% "Model verified and installed"
   qsTrId("current-model-installed"))
  case "checking": return (
   //% "Checking model integrity"
   qsTrId("current-model-checking"))
  case "downloading": return (
   //% "Downloading model"
   qsTrId("current-model-downloading"))
  case "integrity-error": return (
   //% "Model integrity check failed. Download again."
   qsTrId("current-model-integrity-error"))
  case "network-error": return (
   //% "Download failed. Check your connection and retry."
   qsTrId("current-model-network-error"))
  case "storage-error": return (
   //% "Could not access model storage."
   qsTrId("current-model-storage-error"))
  case "space-error": return (
   //% "At least 150 MB of free storage is required."
   qsTrId("current-model-space-error"))
  case "manifest-error": return (
   //% "Model information is invalid."
   qsTrId("current-model-manifest-error"))
  case "cancelled": return (
   //% "Operation cancelled"
   qsTrId("current-model-cancelled"))
  default: return (
   //% "Model not installed — keyword fallback"
   qsTrId("current-model-missing"))
  }
 }
 SilicaFlickable {
  anchors.fill: parent
  contentHeight: body.height + Theme.paddingLarge
   PullDownMenu {
    MenuItem {  text:
//% "Reset learned interests"
qsTrId("current-reset-learned-interests"); onClicked: resetRemorse.execute(
//% "Reset learned interests"
qsTrId("current-reset-learned-interests"), function() { news.resetLearning() }) }
    MenuItem { visible: news.neuralAvailable;  text:
//% "Clear intelligence cache"
qsTrId("current-neural-clear-cache"); onClicked: neuralRemorse.execute(
//% "Clear intelligence cache"
qsTrId("current-neural-clear-cache"),function(){news.clearNeuralCache()}) }
    MenuItem { visible: !!manager && !manager.busy && !manager.ready && manager.hasFiles;  text:
   //% "Verify existing model"
   qsTrId("current-model-verify"); onClicked: manager.verify() }
    MenuItem { visible: !!manager && !manager.busy && manager.hasFiles;  text:
   //% "Remove model"
   qsTrId("current-model-remove"); onClicked: removeRemorse.execute(text,function(){news.removeNeuralModel()}) }
   }

  VerticalScrollDecorator {}
  Column {
   id: body
   width: parent.width
   spacing: Theme.paddingMedium
   PageHeader { title:
//% "On-device intelligence"
qsTrId("current-neural-settings") }

 TextSwitch { visible: news.neuralAvailable; width: parent.width; text:
//% "Intelligent recommendations"
qsTrId("current-neural-recommendations"); description:
//% "Use headline similarity to improve For You."
qsTrId("current-neural-recommendations-desc"); checked: news.neuralRecommendations; automaticCheck: false; onClicked: news.setNeuralRecommendations(!news.neuralRecommendations) }
 TextSwitch { visible: news.neuralAvailable; width: parent.width; text:
//% "Intelligent story grouping"
qsTrId("current-neural-coverage"); description:
//% "Find related reports from different publications."
qsTrId("current-neural-coverage-desc"); checked: news.neuralCoverage; automaticCheck: false; onClicked: news.setNeuralCoverage(!news.neuralCoverage) }
 Label { visible: news.neuralAvailable && (!manager || manager.ready); x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: news.neuralStatus; color: Theme.secondaryColor }
 Label { visible: news.neuralAvailable; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
//% "Headline analysis runs locally. No reading history or embeddings are sent to an AI service."
qsTrId("current-neural-privacy"); color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }


   SectionHeader { visible: !!manager; text:
   //% "Language model"
   qsTrId("current-model-heading") }
   Label { visible: !!manager; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
   //% "Multilingual E5 Small · MIT licence · 124 MB download. Mobile data charges may apply."
   qsTrId("current-model-details"); color: Theme.secondaryColor }
   Label { visible: !!manager; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text: manager ? modelStatus(manager.state) : ""; color: Theme.highlightColor }
   ProgressBar { visible: !!manager && manager.busy; width: parent.width; minimumValue: 0; maximumValue: 1; value: manager ? manager.progress : 0; valueText: Math.round(value*100)+"%" }
   Button { visible: !!manager && !manager.busy && !manager.ready; enabled: visible; anchors.horizontalCenter: parent.horizontalCenter; text:
   //% "Download model"
   qsTrId("current-model-download"); onClicked: manager.download() }
   Button { visible: !!manager && manager.busy; anchors.horizontalCenter: parent.horizontalCenter; text:
   //% "Cancel"
   qsTrId("current-model-cancel"); onClicked: manager.cancel() }


   Label { visible: !!manager && !manager.ready; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
   //% "Without a verified model, Current uses keyword-based recommendations and coverage."
   qsTrId("current-model-fallback"); color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
   Label { visible: !!manager; x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; text:
   //% "Original model: intfloat and E5 contributors. ONNX conversion: Xenova."
   qsTrId("current-model-attribution"); color: Theme.secondaryColor; font.pixelSize: Theme.fontSizeSmall }
  }
 }
}
