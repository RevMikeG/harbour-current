import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var countries: []
 property var languageNames: ({"en":qsTrId("current-language-en"),"de":qsTrId("current-language-de"),"fr":qsTrId("current-language-fr"),"es":qsTrId("current-language-es"),"it":qsTrId("current-language-it"),"nl":qsTrId("current-language-nl"),"pl":qsTrId("current-language-pl"),"el":qsTrId("current-language-el"),"sv":qsTrId("current-language-sv"),"ro":qsTrId("current-language-ro"),"hr":qsTrId("current-language-hr"),"pt":qsTrId("current-language-pt"),"no":qsTrId("current-language-no"),"da":qsTrId("current-language-da"),"uk":qsTrId("current-language-uk"),"ru":qsTrId("current-language-ru"),"cs":qsTrId("current-language-cs"),"hu":qsTrId("current-language-hu"),"sr":qsTrId("current-language-sr"),"ca":qsTrId("current-language-ca"),"tr":qsTrId("current-language-tr"),"sk":qsTrId("current-language-sk"),"sq":qsTrId("current-language-sq"),"fi":qsTrId("current-language-fi")})
 function languageChoices() {
  var codes=Object.keys(languageNames)
  var sources=news.sources
  for(var i=0;i<sources.length;i++) if(codes.indexOf(sources[i].language)<0) codes.push(sources[i].language)
  return codes.map(function(code){return {code:code,label:languageNames[code]||code}}).sort(function(a,b){return a.label.toLocaleLowerCase().localeCompare(b.label.toLocaleLowerCase())})
 }
 function countryIndex() {
  for(var i=0;i<countries.length;i++) if(countries[i].code===news.editionCountry)return i+1
  return 0
 }
 allowedOrientations: Orientation.All
 SilicaFlickable {
  anchors.fill: parent
  contentHeight: fields.height+Theme.paddingLarge
  VerticalScrollDecorator {}
  Column {
   id: fields
   width: parent.width
   spacing: Theme.paddingSmall
   PageHeader { title: qsTrId("current-edition-preferences") }
   ComboBox {
    width: parent.width
    label: qsTrId("current-primary-edition")
    currentIndex: page.countryIndex()
    menu: ContextMenu {
     MenuItem { text: qsTrId("current-international-edition"); onClicked: news.setEditionCountry("world") }
     Repeater { model: page.countries; MenuItem { text:modelData.label; onClicked:news.setEditionCountry(modelData.code) } }
    }
   }
   ComboBox {
    visible: news.editionCountry==="GB"
    width: parent.width
    label: qsTrId("current-local-region")
    property var regions: ["UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London"]
    currentIndex: Math.max(0,regions.indexOf(news.region))
    menu: ContextMenu {
     MenuItem { text: qsTrId("current-united-kingdom"); onClicked: news.setRegion("UK") }
     MenuItem { text: qsTrId("current-yorkshire"); onClicked: news.setRegion("Yorkshire") }
     MenuItem { text: qsTrId("current-scotland"); onClicked: news.setRegion("Scotland") }
     MenuItem { text: qsTrId("current-wales"); onClicked: news.setRegion("Wales") }
     MenuItem { text: qsTrId("current-northern-ireland"); onClicked: news.setRegion("Northern Ireland") }
     MenuItem { text: qsTrId("current-north-west"); onClicked: news.setRegion("North West") }
     MenuItem { text: qsTrId("current-london"); onClicked: news.setRegion("London") }
    }
   }
   SectionHeader { text: qsTrId("current-preferred-languages") }
   TextSwitch {
    width: parent.width
    text: qsTrId("current-restrict-languages")
    description: qsTrId("current-restrict-languages-help")
    checked: news.restrictLanguages
    automaticCheck: false
    onClicked: news.setRestrictLanguages(!checked)
   }
   Repeater {
    model: page.languageChoices()
    TextSwitch {
     width: parent.width
     text: modelData.label
     checked: news.preferredLanguages.indexOf(modelData.code)>=0
     automaticCheck: false
     enabled: !checked || news.preferredLanguages.length>1
     onClicked: news.setPreferredLanguage(modelData.code,!checked)
    }
   }
   SectionHeader { text: qsTrId("current-wider-news-discovery") }
   ComboBox {
    width: parent.width
    label: qsTrId("current-discovery-language")
    currentIndex: news.language==="de"?1:0
    menu: ContextMenu {
     MenuItem { text: qsTrId("current-english"); onClicked: news.setLanguage("en") }
     MenuItem { text: qsTrId("current-german"); onClicked: news.setLanguage("de") }
    }
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; color: Theme.secondaryColor; text: qsTrId("current-edition-help") }
  }
 }
}
