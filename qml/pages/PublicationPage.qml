import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var navigationStack
 property string publication: ""
 property var stories: []
 property bool requestedRefresh: false
 property double clockNow: Date.now()
 allowedOrientations: Orientation.All
 function reload(){stories=news.publicationArticles(publication)}
 function age(timestamp){
  var seconds=Math.max(0,Math.floor(clockNow/1000-Number(timestamp)))
  if(seconds<60)
return /*% "Just now" */ qsTrId("current-just-now")
  if(seconds<3600)
return /*% "%n minute(s) ago" */ qsTrId("current-n-minute-s-ago",Math.floor(seconds/60))
  if(seconds<86400)
return /*% "%n hour(s) ago" */ qsTrId("current-n-hour-s-ago",Math.floor(seconds/3600))
  if(seconds<604800)
return /*% "%n day(s) ago" */ qsTrId("current-n-day-s-ago",Math.floor(seconds/86400))
  return Qt.formatDateTime(new Date(Number(timestamp)*1000),Qt.DefaultLocaleShortDate)
 }
 onPublicationChanged: reload()
 Component.onCompleted: reload()
 Connections { target:news; onChanged:page.reload() }
 Timer { interval:60000; repeat:true; running:page.status===PageStatus.Active; onTriggered:page.clockNow=Date.now() }
 SilicaListView {
  anchors.fill: parent
  model: page.stories
  header: Column {
   width: parent.width
   PageHeader { title:page.publication }
   Label { visible:page.requestedRefresh; x:Theme.horizontalPageMargin; width:parent.width-2*x; wrapMode:Text.Wrap; text:news.status; color:Theme.secondaryHighlightColor }
  }
  PullDownMenu {
   MenuItem {
    text:
//% "Refresh publication"
qsTrId("current-refresh-publication")
    enabled:!news.busy&&!news.validatingSource&&news.sources.some(function(s){return s.name===page.publication&&s.enabled})
    onClicked:{page.requestedRefresh=true;news.refreshPublication(page.publication)}
   }
  }
  delegate: ListItem {
   id: articleRow
   width: ListView.view.width
   contentHeight:Math.max(Theme.itemSizeMedium,article.height+2*Theme.paddingLarge)
   onClicked:page.navigationStack.push(Qt.resolvedUrl("ArticlePage.qml"),{story:modelData,navigationStack:page.navigationStack})
   Column {
    id:article
    x:Theme.horizontalPageMargin
    width:parent.width-2*x
    anchors.verticalCenter:parent.verticalCenter
    spacing:Theme.paddingSmall
    Label { width:parent.width; text:modelData.title; textFormat:Text.PlainText; wrapMode:Text.Wrap; color:articleRow.highlighted?Theme.highlightColor:modelData.read?Theme.secondaryColor:Theme.primaryColor }
    Label { width:parent.width; visible:!!modelData.summary; text:modelData.summary||""; textFormat:Text.PlainText; wrapMode:Text.Wrap; maximumLineCount:3; elide:Text.ElideRight; font.pixelSize:Theme.fontSizeSmall; color:Theme.secondaryColor }
    Label { width:parent.width; text:(modelData.read?
//% "Read"
qsTrId("current-read")+" · ":"")+page.age(modelData.published); color:Theme.secondaryColor; font.pixelSize:Theme.fontSizeSmall }
   }
   menu:ContextMenu {
    MenuItem { text:modelData.saved?
//% "Remove saved article"
qsTrId("current-remove-saved-article"):
//% "Save article"
qsTrId("current-save-article"); onClicked:news.save(modelData.url) }
    MenuItem { text:
//% "More like this"
qsTrId("current-more-like-this"); onClicked:news.feedback(modelData.url,6) }
    MenuItem { text:
//% "Less like this"
qsTrId("current-less-like-this"); onClicked:news.feedback(modelData.url,-6) }
   }
  }
  ViewPlaceholder { enabled:!news.busy&&page.stories.length===0; text:
//% "No articles"
qsTrId("current-no-articles"); hintText:
//% "Pull down to refresh"
qsTrId("current-pull-down-to-refresh") }
  VerticalScrollDecorator {}
 }
}
