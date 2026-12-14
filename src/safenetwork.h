#pragma once
#include <QUrl>
#include <QSet>
namespace SafeNetwork {
inline bool httpsEndpoint(const QUrl &url) {
 return url.isValid() && url.scheme()=="https" && !url.host().isEmpty()
     && url.userInfo().isEmpty() && (url.port()==-1 || url.port()==443);
}
inline QUrl redirect(const QUrl &origin,const QUrl &location,int hops) {
 if(hops>=3 || location.isEmpty() || !httpsEndpoint(origin))return {};
 const auto next=origin.resolved(location);
 if(!httpsEndpoint(next) || next.host().compare(origin.host(),Qt::CaseInsensitive)!=0)return {};
 return next;
}
// RSS redirects stay on the original publisher host, with one explicit migration.
inline QUrl feedRedirect(const QUrl &origin,const QUrl &current,const QUrl &location,int hops,const QSet<QUrl> &visited) {
 if(hops>=3 || location.isEmpty() || !httpsEndpoint(origin) || !httpsEndpoint(current))return {};
 auto next=current.resolved(location);next.setFragment(QString());
 if(!httpsEndpoint(next)||visited.contains(next))return {};
 const auto host=origin.host().toLower(),target=next.host().toLower();
 if(target!=host && !(host=="www.theregister.com" && target=="api.theregister.com"))return {};
 return next;
}
}
