#pragma once
#include <QUrl>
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
}
