import QtQuick 2.0
import Sailfish.Silica 1.0
CoverBackground {
 Column {
 anchors.centerIn: parent
 width: parent.width - 2*Theme.paddingMedium
 spacing: Theme.paddingMedium
 Label { width: parent.width; text: qsTr("Current"); color: Theme.highlightColor; font.pixelSize: Theme.fontSizeLarge; horizontalAlignment: Text.AlignHCenter }
 Label { width: parent.width; text: news.busy ? qsTr("Refreshing news…") : news.articles.length ? news.articles[0].title : qsTr("No cached stories"); textFormat: Text.PlainText; wrapMode: Text.Wrap; maximumLineCount: 4; elide: Text.ElideRight; color: Theme.primaryColor; font.pixelSize: Theme.fontSizeSmall }
 }
}
