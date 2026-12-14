import QtQuick 2.0
import Sailfish.Silica 1.0
CoverBackground {
 Column {
 anchors.centerIn: parent
 width: parent.width - 2*Theme.paddingMedium
 spacing: Theme.paddingMedium
 Label { width: parent.width; text: 
 //% "Current"
 qsTrId("current-current"); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeLarge; horizontalAlignment: Text.AlignHCenter }
 Label { width: parent.width; text: news.busy ? 
 //% "Refreshing news…"
 qsTrId("current-refreshing-news") : news.articles.length ? news.articles[0].title : 
 //% "No cached stories"
 qsTrId("current-no-cached-stories"); textFormat: Text.PlainText; wrapMode: Text.Wrap; maximumLineCount: 4; elide: Text.ElideRight; color: Theme.primaryColor; font.pixelSize: Theme.fontSizeSmall }
 }
}
