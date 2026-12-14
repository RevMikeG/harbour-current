import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 allowedOrientations: Orientation.All
 SilicaListView {
 anchors.fill: parent
 model: news.interests
 header: PageHeader { title: 
 //% "Learned interests"
 qsTrId("current-learned-interests") }
 delegate: ListItem {
 id: interestRow
 width: ListView.view.width
 contentHeight: Theme.itemSizeMedium
 Label { x: Theme.horizontalPageMargin; anchors.verticalCenter: parent.verticalCenter; width: parent.width-2*x; truncationMode: TruncationMode.Fade; color: interestRow.highlighted ? Theme.highlightColor : Theme.primaryColor; text: modelData.word + "  " + Number(modelData.weight).toFixed(1); textFormat: Text.PlainText }
 menu: ContextMenu { MenuItem { text: 
 //% "Forget interest"
 qsTrId("current-forget-interest"); onClicked: news.removeInterest(modelData.word) } }
 }
 ViewPlaceholder { enabled: news.interests.length===0; text: 
 //% "No learned interests yet"
 qsTrId("current-no-learned-interests-yet") }
 VerticalScrollDecorator {}
 }
}
