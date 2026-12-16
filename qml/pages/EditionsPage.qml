import QtQuick 2.0
import Sailfish.Silica 1.0
Page {
 id: page
 property var countries: []
 property var languageNames: ({"en":
//% "English"
qsTrId("current-language-en"),"de":
//% "German"
qsTrId("current-language-de"),"fr":
//% "French"
qsTrId("current-language-fr"),"es":
//% "Spanish"
qsTrId("current-language-es"),"it":
//% "Italian"
qsTrId("current-language-it"),"nl":
//% "Dutch"
qsTrId("current-language-nl"),"pl":
//% "Polish"
qsTrId("current-language-pl"),"el":
//% "Greek"
qsTrId("current-language-el"),"sv":
//% "Swedish"
qsTrId("current-language-sv"),"ro":
//% "Romanian"
qsTrId("current-language-ro"),"hr":
//% "Croatian"
qsTrId("current-language-hr"),"pt":
//% "Portuguese"
qsTrId("current-language-pt"),"no":
//% "Norwegian"
qsTrId("current-language-no"),"da":
//% "Danish"
qsTrId("current-language-da"),"uk":
//% "Ukrainian"
qsTrId("current-language-uk"),"ru":
//% "Russian"
qsTrId("current-language-ru"),"cs":
//% "Czech"
qsTrId("current-language-cs"),"hu":
//% "Hungarian"
qsTrId("current-language-hu"),"sr":
//% "Serbian"
qsTrId("current-language-sr"),"ca":
//% "Catalan"
qsTrId("current-language-ca"),"tr":
//% "Turkish"
qsTrId("current-language-tr"),"sk":
//% "Slovak"
qsTrId("current-language-sk"),"sq":
//% "Albanian"
qsTrId("current-language-sq"),"fi":
//% "Finnish"
qsTrId("current-language-fi")})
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
   PageHeader { title:
//% "News editions and languages"
qsTrId("current-edition-preferences") }
   ComboBox {
    width: parent.width
    label:
//% "Primary edition"
qsTrId("current-primary-edition")
    currentIndex: page.countryIndex()
    menu: ContextMenu {
     MenuItem { text:
//% "International"
qsTrId("current-international-edition"); onClicked: news.setEditionCountry("world") }
     Repeater { model: page.countries; MenuItem { text:modelData.label; onClicked:news.setEditionCountry(modelData.code) } }
    }
   }
   ComboBox {
    visible: news.editionCountry==="GB"
    width: parent.width
    label:
//% "Local region"
qsTrId("current-local-region")
    property var regions: ["UK","Yorkshire","Scotland","Wales","Northern Ireland","North West","London"]
    currentIndex: Math.max(0,regions.indexOf(news.region))
    menu: ContextMenu {
     MenuItem { text:
//% "United Kingdom"
qsTrId("current-united-kingdom"); onClicked: news.setRegion("UK") }
     MenuItem { text:
//% "Yorkshire"
qsTrId("current-yorkshire"); onClicked: news.setRegion("Yorkshire") }
     MenuItem { text:
//% "Scotland"
qsTrId("current-scotland"); onClicked: news.setRegion("Scotland") }
     MenuItem { text:
//% "Wales"
qsTrId("current-wales"); onClicked: news.setRegion("Wales") }
     MenuItem { text:
//% "Northern Ireland"
qsTrId("current-northern-ireland"); onClicked: news.setRegion("Northern Ireland") }
     MenuItem { text:
//% "North West"
qsTrId("current-north-west"); onClicked: news.setRegion("North West") }
     MenuItem { text:
//% "London"
qsTrId("current-london"); onClicked: news.setRegion("London") }
    }
   }
   SectionHeader { text:
//% "Preferred news languages"
qsTrId("current-preferred-languages") }
   TextSwitch {
    width: parent.width
    text:
//% "Only preferred languages"
qsTrId("current-restrict-languages")
    description:
//% "When enabled, filter optional and custom subscriptions by language. Their enabled settings are preserved."
qsTrId("current-restrict-languages-help")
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
   SectionHeader { text:
//% "Wider news discovery"
qsTrId("current-wider-news-discovery") }
   ComboBox {
    width: parent.width
    label:
//% "Discovery language"
qsTrId("current-discovery-language")
    currentIndex: news.language==="de"?1:0
    menu: ContextMenu {
     MenuItem { text:
//% "English"
qsTrId("current-english"); onClicked: news.setLanguage("en") }
     MenuItem { text:
//% "German"
qsTrId("current-german"); onClicked: news.setLanguage("de") }
    }
   }
   Label { x: Theme.horizontalPageMargin; width: parent.width-2*x; wrapMode: Text.Wrap; color: Theme.secondaryColor; text:
//% "Refresh after changes. Enable publications in News sources. Discovery supports English and German independently of the interface language."
qsTrId("current-edition-help") }
  }
 }
}
