import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var navigationStack: pageStack
 property bool problemsOnly: false
 property var records: news.feedHealth
 property var rows: records.filter(function(r){return !page.problemsOnly||r.state==="failed"||r.state==="retrying"}).sort(function(a,b){return a.name.toLocaleLowerCase().localeCompare(b.name.toLocaleLowerCase())})
 allowedOrientations: Orientation.All
 function stateLabel(state){
  switch(state){
   case "ok": return qsTrId("current-health-ok")
   case "failed": return qsTrId("current-health-failed")
   case "loading": return qsTrId("current-health-loading")
   case "retrying": return qsTrId("current-health-retrying")
   default: return qsTrId("current-health-unknown")
  }
 }
 function reasonLabel(row){
  if(row.state!=="failed")return ""
  switch(row.reason){
   case "timeout": return qsTrId("current-health-timeout")
   case "oversize": return qsTrId("current-health-oversize")
   case "redirect": return qsTrId("current-health-redirect")
   case "http":
    switch(Number(row.http)){
     case 401: return qsTrId("current-health-auth")
     case 402: return qsTrId("current-health-payment")
     case 403: return qsTrId("current-health-forbidden")
     case 404: return qsTrId("current-health-not-found")
     case 429: return qsTrId("current-health-rate-limit")
     default: return qsTrId("current-health-http")
    }
   case "network": return qsTrId("current-health-network")
   case "database": return qsTrId("current-health-database")
   default: return qsTrId("current-health-xml")
  }
 }
 function timestamp(value){
  return Number(value)>0?Qt.formatDateTime(new Date(Number(value)*1000),Qt.DefaultLocaleShortDate):qsTrId("current-health-never")
 }
 SilicaListView {
  anchors.fill:parent
  model:page.rows
  header:Column {
   width:parent.width
   PageHeader { title:qsTrId("current-feed-health") }
   Label { x:Theme.horizontalPageMargin; width:parent.width-2*x; visible:!!news.refreshSummary; text:news.refreshSummary; wrapMode:Text.Wrap; color:Theme.highlightColor }
   TextSwitch { width:parent.width; text:qsTrId("current-health-problems-only"); checked:page.problemsOnly; automaticCheck:false; onClicked:page.problemsOnly=!page.problemsOnly }
  }
  PullDownMenu {
   MenuItem { text:qsTrId("current-refresh"); enabled:!news.busy&&!news.validatingSource; onClicked:news.refresh() }
  }
  delegate:ListItem {
   id: healthRow
   width:ListView.view.width
   property string sourceName:modelData.name
   contentHeight:Math.max(Theme.itemSizeLarge,details.height+2*Theme.paddingMedium)
   onClicked:page.navigationStack.push(Qt.resolvedUrl("PublicationPage.qml"),{publication:sourceName,navigationStack:page.navigationStack})
   Column {
    id:details
    x:Theme.horizontalPageMargin
    width:parent.width-2*x
    anchors.verticalCenter:parent.verticalCenter
    spacing:Theme.paddingSmall
    Label { width:parent.width; text:healthRow.sourceName; textFormat:Text.PlainText; wrapMode:Text.Wrap; color:healthRow.highlighted?Theme.highlightColor:Theme.primaryColor }
    Label { width:parent.width; text:page.stateLabel(modelData.state)+(Number(modelData.http)>0?" · HTTP "+modelData.http:"")+(page.reasonLabel(modelData)? " · "+page.reasonLabel(modelData):""); wrapMode:Text.Wrap; textFormat:Text.PlainText; color:modelData.state==="failed"?Theme.highlightColor:Theme.secondaryColor; font.pixelSize:Theme.fontSizeSmall }
    Label { width:parent.width; text:qsTrId("current-health-last-success").arg(page.timestamp(modelData.success)); wrapMode:Text.Wrap; color:Theme.secondaryColor; font.pixelSize:Theme.fontSizeSmall }
    Label { width:parent.width; text:qsTrId("current-health-last-attempt").arg(page.timestamp(modelData.attempt)); wrapMode:Text.Wrap; color:Theme.secondaryColor; font.pixelSize:Theme.fontSizeSmall }
   }
   menu:ContextMenu {
    MenuItem { text:qsTrId("current-refresh-publication"); enabled:!news.busy&&!news.validatingSource; onClicked:news.refreshPublication(healthRow.sourceName) }
    MenuItem { text:qsTrId("current-health-disable"); enabled:!news.busy&&!news.validatingSource; onClicked:{var name=healthRow.sourceName;healthRow.remorseAction(qsTrId("current-health-disable"),function(){news.setSourceEnabled(name,false)})} }
   }
  }
  ViewPlaceholder { enabled:page.rows.length===0; text:page.problemsOnly?qsTrId("current-health-no-problems"):qsTrId("current-no-subscriptions") }
  VerticalScrollDecorator {}
 }
}
